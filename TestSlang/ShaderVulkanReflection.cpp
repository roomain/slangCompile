#include "ShaderVulkanReflection.h"
#include "enumerate.h"
#include "VulkanShaderInitializers.h"
#include "VulkanPipelineInitializer.h"
#include "ShaderDataDescription.h"


[[nodiscard]] constexpr VkDescriptorType convert(const SpvReflectDescriptorType a_reflectDesc)
{
	switch (a_reflectDesc)
	{
	case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER:
		return VK_DESCRIPTOR_TYPE_SAMPLER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
		return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
		return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE:
		return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
		return VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
		return VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
		return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER:
		return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
		return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
		return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
	case SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
		return VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT;
	case SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
		return VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR;
	case SPV_REFLECT_DESCRIPTOR_TYPE_TENSOR_ARM:
		return VK_DESCRIPTOR_TYPE_TENSOR_ARM;
	}
	return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
}


void ShaderVulkanReflection::setupInputBindings()
{
	std::vector<SpvReflectInterfaceVariable*> bindingInReflect;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateInputVariables, bindingInReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderModule))
	{
		// todo
	}

	if (!bindingInReflect.empty())
	{
		VkPipelineVertexInputStateCreateInfo input = createPipelineVertexInputState();
		for (auto pBindingReflect : bindingInReflect)
		{
			//todo
		}
	}
}

void ShaderVulkanReflection::setupOutputBindings()
{
	std::vector<SpvReflectInterfaceVariable*> bindingOutReflect;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateOutputVariables, bindingOutReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderModule))
	{
		// todo
	}

	if (!bindingOutReflect.empty())
	{
		for (auto pBindingReflect : bindingOutReflect)
		{
			//pBindingReflect->location;
			//todo
		}
	}
}

void ShaderVulkanReflection::setupUniformBinding()
{
	std::vector<SpvReflectDescriptorBinding*> bindingReflect;// (bindCount);
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateDescriptorBindings, bindingReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderModule))
	{
		// todo
	}

	if (!bindingReflect.empty())
	{
		switch (m_shaderStage)
		{

		}

		for (auto pBindingReflect : bindingReflect)
		{
			m_uniformBindings.emplace_back(initDescriptorSetLayoutBinding(
				convert(pBindingReflect->descriptor_type), m_shaderStage, pBindingReflect->binding, pBindingReflect->count
			));
			// todo if sampler ?
		}
	}
}

void ShaderVulkanReflection::setupPushConstants()
{
	std::vector<SpvReflectBlockVariable*> pushConst;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumeratePushConstantBlocks, pushConst, SPV_REFLECT_RESULT_SUCCESS, &m_shaderModule))
	{
		// todo
	}

	if (!pushConst.empty())
	{
		VkPushConstantRange pushConstant{
			.stageFlags = static_cast<VkShaderStageFlags>(m_shaderStage),
			.offset = 0
		};

		for (auto pBindingReflect : pushConst)
		{
			pushConstant.size = pBindingReflect->size;
		}
	}
}

ShaderVulkanReflection::ShaderVulkanReflection(const Binary& a_data, const ShaderDescription& a_description) : 
	m_shaderStage{ a_description.shaderStage }
{
	SpvReflectResult result = spvReflectCreateShaderModule(
		a_data.size(), a_data.data(), &m_shaderModule);

	if (result != SPV_REFLECT_RESULT_SUCCESS)
	{
		// todo error
	}

	switch (m_shaderStage)
	{
	case VK_SHADER_STAGE_VERTEX_BIT:
		setupInputBindings();
		break;

	case VK_SHADER_STAGE_FRAGMENT_BIT:
		setupOutputBindings();
		break;

	default:
		break;
	}

	setupUniformBinding();
	setupPushConstants();
}

ShaderVulkanReflection::~ShaderVulkanReflection()
{
	spvReflectDestroyShaderModule(&m_shaderModule);
}