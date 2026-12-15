#include "ShaderGLSLCompiler.h"
#include <filesystem>
#include <glslang/Public/ShaderLang.h>
#include <glslang/Public/ResourceLimits.h>
#include <glslang/SPIRV/GlslangToSpv.h>


int ShaderGLSLCompiler::getShaderInfo(const std::string& a_filename, ShaderDescription& a_desc)
{
	std::filesystem::path path(a_filename);
	const auto extension = path.extension().string();
	const auto fileNameWithoutExt = path.filename().string();
	memcpy_s(a_desc.dataName.data(), a_desc.dataName.size(), fileNameWithoutExt.c_str(), fileNameWithoutExt.size());
	if (extension.compare(".vert") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_VERTEX_BIT;
		return EShLangVertex;
	}
	else if (extension.compare(".tesc") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
		return EShLangTessControl;
	}
	else if (extension.compare(".tese") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
		return EShLangTessEvaluation;
	}
	else if (extension.compare(".geom") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_GEOMETRY_BIT;
		return EShLangGeometry;
	}
	else if (extension.compare(".frag") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_FRAGMENT_BIT;
		return EShLangFragment;
	}
	else if (extension.compare(".comp") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_COMPUTE_BIT;
		return EShLangCompute;
	}
	else if (extension.compare(".task") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_TASK_BIT_EXT;
		return EShLangTask;
	}
	else if (extension.compare(".mesh") == 0)
	{
		a_desc.shaderStage = VK_SHADER_STAGE_MESH_BIT_EXT;
		return EShLangMesh;
	}

	return -1;
}

CompilerError ShaderGLSLCompiler::internal_compile(const std::string& a_filename)
{
	ShaderDescription desc;
	memcpy_s(desc.entryName.data(), desc.entryName.size(), "main", sizeof("main"));

	if (!m_bIsInittialized)
		return CompilerError{ CompilerError::Type::InitError,  "GLSLANG not initialized" };

	std::ifstream file(a_filename, std::ios::ate);
	if (!file.good())
		return CompilerError{ CompilerError::Type::InitError,  "Can't read file" };

	auto fileSize = file.tellg();
	file.seekg(0);

	std::vector<char> code(fileSize);
	file.read(code.data(), fileSize);

	const auto glslType = static_cast<EShLanguage>(getShaderInfo(a_filename, desc));
	glslang::TShader shader(glslType);
	const char* src = code.data();
	shader.setStrings(&src, 1);

	shader.setEnvInput(
		glslang::EShSourceGlsl,
		glslType,
		glslang::EShClientVulkan,
		450
	);

	shader.setEnvClient(
		glslang::EShClientVulkan,
		glslang::EShTargetVulkan_1_2
	);

	shader.setEnvTarget(
		glslang::EShTargetSpv,
		glslang::EShTargetSpv_1_5
	);

	// Options GLSL → SPIR-V
	const auto msgTypes = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);

	if (!shader.parse(GetDefaultResources(),
		450,              // version GLSL
		false,            // forward compatible
		msgTypes))
	{
		return CompilerError{ CompilerError::Type::CompileError, shader.getInfoLog() };
	}

	glslang::TProgram program;
	program.addShader(&shader);

	if (!program.link(msgTypes))
		return CompilerError{ CompilerError::Type::LinkError, shader.getInfoLog() };

	// Génération du SPIR-V
	std::vector<uint32_t> spirv;

	glslang::SpvOptions spvOptions{
		.generateDebugInfo = true,
		.disableOptimizer = false,
		.optimizeSize = true,
		.optimizePerformance = true
	};

	spv::SpvBuildLogger logger;
	auto intermediate = program.getIntermediate(glslType);
	if (intermediate == nullptr)
		return CompilerError{ CompilerError::Type::SpirvGen, "No intermediate" };
	glslang::GlslangToSpv(
		*intermediate,
		spirv,
		&logger,
		&spvOptions
	);

	if (spirv.empty())
		return CompilerError{ CompilerError::Type::SpirvGen, logger.getAllMessages() };

	Binary spirvBin(spirv.size() * sizeof(uint32_t));
	memcpy_s(spirvBin.data(), spirvBin.size(), spirv.data(), spirvBin.size());

	desc.dataSize = spirvBin.size();
	append(desc, spirvBin);

	return CompilerError{};
}

ShaderGLSLCompiler::ShaderGLSLCompiler()
{
	m_bIsInittialized = glslang::InitializeProcess();
}

ShaderGLSLCompiler::~ShaderGLSLCompiler()
{
	if (m_bIsInittialized)
		glslang::FinalizeProcess();
}