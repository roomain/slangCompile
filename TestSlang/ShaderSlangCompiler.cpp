#include "ShaderSlangCompiler.h"
#include <filesystem>


VkShaderStageFlagBits ShaderSlangCompiler::convert(const SlangStage a_stage)
{
	switch (a_stage)
	{
	case SLANG_STAGE_VERTEX:
		return VK_SHADER_STAGE_VERTEX_BIT;
	case SLANG_STAGE_HULL:
		return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
	case SLANG_STAGE_DOMAIN:
		return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
	case SLANG_STAGE_GEOMETRY:
		return VK_SHADER_STAGE_GEOMETRY_BIT;
	case SLANG_STAGE_FRAGMENT:
		return VK_SHADER_STAGE_FRAGMENT_BIT;
	case SLANG_STAGE_COMPUTE:
		return VK_SHADER_STAGE_COMPUTE_BIT;
	case SLANG_STAGE_RAY_GENERATION:
		return VK_SHADER_STAGE_RAYGEN_BIT_KHR;
	case SLANG_STAGE_INTERSECTION:
		return VK_SHADER_STAGE_INTERSECTION_BIT_KHR;
	case SLANG_STAGE_ANY_HIT:
		return VK_SHADER_STAGE_ANY_HIT_BIT_KHR;
	case SLANG_STAGE_CLOSEST_HIT:
		return VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR;
	case SLANG_STAGE_MISS:
		return VK_SHADER_STAGE_MISS_BIT_KHR;
	case SLANG_STAGE_CALLABLE:
		return VK_SHADER_STAGE_CALLABLE_BIT_KHR;
	case SLANG_STAGE_MESH:
		return VK_SHADER_STAGE_MESH_BIT_EXT;
	case SLANG_STAGE_AMPLIFICATION:
		return VK_SHADER_STAGE_TASK_BIT_EXT;
	default:
		break;
	}
	return VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;
}

bool ShaderSlangCompiler::getEntryPoints(slang::IModule* a_module, std::vector<EntryPoint>& a_entryPoints)const
{
	const SlangInt32 entryPointCount = a_module->getDefinedEntryPointCount();
	a_entryPoints.resize(entryPointCount);
	for (SlangInt32 index = 0; index < entryPointCount; ++index)
	{
		if (SLANG_FAILED(a_module->getDefinedEntryPoint(index, a_entryPoints[index].entryPoint.writeRef())))
			return false;

		auto programLayout = a_entryPoints[index].entryPoint->getLayout();
		auto pReflection = programLayout->getEntryPointByIndex(0);
		a_entryPoints[index].stage = convert(pReflection->getStage());
		a_entryPoints[index].name = pReflection->getName();
	}

	return true;
}

ShaderSlangCompiler::ShaderSlangCompiler() : Compiler{}
{
	// global session
	if (SLANG_SUCCEEDED(slang::createGlobalSession(m_globalSession.writeRef())))
	{
		slang::TargetDesc target;
		slang::SessionDesc sessionDesc;
		target.format = SLANG_SPIRV;
		target.profile = m_globalSession->findProfile("spirv_1_5");
		sessionDesc.targetCount = 1;
		sessionDesc.targets = &target;
		m_globalSession->createSession(sessionDesc, m_session.writeRef());
	}

}

ShaderSlangCompiler::~ShaderSlangCompiler()
{
	slang::shutdown();
}

CompilerError ShaderSlangCompiler::internal_compile(const std::string& a_filename)
{
	if (!m_session)
		return CompilerError{ CompilerError::Type::InitError,  "No slang session" };


	Slang::ComPtr<slang::IBlob> diagnostics;
	//---------------------------------------
	// Load module
	//---------------------------------------
	auto slangModule = m_session->loadModule(a_filename.c_str(), diagnostics.writeRef());
	if (!slangModule)
	{
		if (diagnostics)
			return CompilerError{ CompilerError::Type::CompileError,
				static_cast<const char*>(diagnostics->getBufferPointer()) };

		return CompilerError{ CompilerError::Type::CompileError, "No slang module" };
	}

	std::vector<EntryPoint> entryPoints;
	if (!getEntryPoints(slangModule, entryPoints))
		return CompilerError{ CompilerError::Type::CompileError, "Can't get entry point" };

	if (entryPoints.empty())
		return CompilerError{ CompilerError::Type::CompileError, "Entry point not found" };

	ShaderDescription desc;
	std::filesystem::path path(a_filename);
	const auto fileNameWithoutExt = path.filename().string();
	memcpy_s(desc.dataName.data(), desc.dataName.size(), fileNameWithoutExt.c_str(), fileNameWithoutExt.size());

	for (const auto& entry : entryPoints)
	{
		//---------------------------------------
		// Compose
		//---------------------------------------
		std::array<slang::IComponentType* const, 2> components = { slangModule, entry.entryPoint };
		Slang::ComPtr<slang::IComponentType> program;

		if (SLANG_FAILED(m_session->createCompositeComponentType(components.data(), 2, program.writeRef(), diagnostics.writeRef())))
		{
			if (diagnostics)
				return CompilerError{ CompilerError::Type::CompileError, static_cast<const char*>(diagnostics->getBufferPointer()) };

			return CompilerError{ CompilerError::Type::CompileError, "Create Composite Component" };
		}


		//---------------------------------------
		// Link
		//---------------------------------------
		Slang::ComPtr<slang::IComponentType> linkedProgram;
		if (SLANG_FAILED(program->link(linkedProgram.writeRef(), diagnostics.writeRef())))
		{
			if (diagnostics)
				return CompilerError{ CompilerError::Type::LinkError,static_cast<const char*>(diagnostics->getBufferPointer()) };

			return CompilerError{ CompilerError::Type::LinkError,"Unknown" };
		}


		//---------------------------------------
		// Generate SPIR-V
		//---------------------------------------
		Slang::ComPtr<slang::IBlob> spirv;
		if (SLANG_FAILED(linkedProgram->getEntryPointCode(0, 0, spirv.writeRef(), diagnostics.writeRef())))
		{
			if (diagnostics)
				return CompilerError{ CompilerError::Type::SpirvGen, static_cast<const char*>(diagnostics->getBufferPointer()) };

			return CompilerError{ CompilerError::Type::SpirvGen, "Unknown" };
		}

		Binary spirvBin(spirv->getBufferSize());
		memcpy(spirvBin.data(), spirv->getBufferPointer(), spirv->getBufferSize());

		desc.dataSize = spirvBin.size();
		memcpy_s(desc.entryName.data(), desc.entryName.size(), entry.name.c_str(), entry.name.size());
		desc.shaderStage = entry.stage; 
		desc.isFirst = compiledCount() == 0;
		append(desc, spirvBin);
	}

	const auto shaderCount = static_cast<unsigned short>(compiledCount());
	for (auto& [descript, binary] : *this)
		descript.count = shaderCount;
	
	return CompilerError{};
}