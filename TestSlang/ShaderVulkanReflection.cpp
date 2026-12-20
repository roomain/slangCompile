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

[[nodiscard]] constexpr VkFormat convert(const SpvReflectFormat a_format)
{
	switch (a_format)
	{
	case SPV_REFLECT_FORMAT_UNDEFINED:
		return VK_FORMAT_UNDEFINED;
	case SPV_REFLECT_FORMAT_R16_UINT:
		return VK_FORMAT_R16_UINT;
	case SPV_REFLECT_FORMAT_R16_SINT:
		return VK_FORMAT_R16_SINT;
	case SPV_REFLECT_FORMAT_R16_SFLOAT:
		return VK_FORMAT_R16_SFLOAT;
	case SPV_REFLECT_FORMAT_R16G16_UINT:
		return VK_FORMAT_R16G16_UINT;
	case SPV_REFLECT_FORMAT_R16G16_SINT:
		return VK_FORMAT_R16G16_SINT;
	case SPV_REFLECT_FORMAT_R16G16_SFLOAT:
		return VK_FORMAT_R16G16_SFLOAT;
	case SPV_REFLECT_FORMAT_R16G16B16_UINT:
		return VK_FORMAT_R16G16B16_UINT;
	case SPV_REFLECT_FORMAT_R16G16B16_SINT:
		return VK_FORMAT_R16G16B16_SINT;
	case SPV_REFLECT_FORMAT_R16G16B16_SFLOAT:
		return VK_FORMAT_R16G16B16_SFLOAT;
	case SPV_REFLECT_FORMAT_R16G16B16A16_UINT:
		return VK_FORMAT_R16G16B16A16_UINT;
	case SPV_REFLECT_FORMAT_R16G16B16A16_SINT:
		return VK_FORMAT_R16G16B16A16_SINT;
	case SPV_REFLECT_FORMAT_R16G16B16A16_SFLOAT:
		return VK_FORMAT_R16G16B16A16_SFLOAT;
	case SPV_REFLECT_FORMAT_R32_UINT:
		return VK_FORMAT_R32_UINT;
	case SPV_REFLECT_FORMAT_R32_SINT:
		return VK_FORMAT_R32_SINT;
	case SPV_REFLECT_FORMAT_R32_SFLOAT:
		return VK_FORMAT_R32_SFLOAT;
	case SPV_REFLECT_FORMAT_R32G32_UINT:
		return VK_FORMAT_R32G32_UINT;
	case SPV_REFLECT_FORMAT_R32G32_SINT:
		return VK_FORMAT_R32G32_SINT;
	case SPV_REFLECT_FORMAT_R32G32_SFLOAT:
		return VK_FORMAT_R32G32_SFLOAT;
	case SPV_REFLECT_FORMAT_R32G32B32_UINT:
		return VK_FORMAT_R32G32B32_UINT;
	case SPV_REFLECT_FORMAT_R32G32B32_SINT:
		return VK_FORMAT_R32G32B32_SINT;
	case SPV_REFLECT_FORMAT_R32G32B32_SFLOAT:
		return VK_FORMAT_R32G32B32_SFLOAT;
	case SPV_REFLECT_FORMAT_R32G32B32A32_UINT:
		return VK_FORMAT_R32G32B32A32_UINT;
	case SPV_REFLECT_FORMAT_R32G32B32A32_SINT:
		return VK_FORMAT_R32G32B32A32_SINT;
	case SPV_REFLECT_FORMAT_R32G32B32A32_SFLOAT:
		return VK_FORMAT_R32G32B32A32_SFLOAT;
	case SPV_REFLECT_FORMAT_R64_UINT:
		return VK_FORMAT_R64_UINT;
	case SPV_REFLECT_FORMAT_R64_SINT:
		return VK_FORMAT_R64_SINT;
	case SPV_REFLECT_FORMAT_R64_SFLOAT:
		return VK_FORMAT_R64_SFLOAT;
	case SPV_REFLECT_FORMAT_R64G64_UINT:
		return VK_FORMAT_R64G64_UINT;
	case SPV_REFLECT_FORMAT_R64G64_SINT:
		return VK_FORMAT_R64G64_SINT;
	case SPV_REFLECT_FORMAT_R64G64_SFLOAT:
		return VK_FORMAT_R64G64_SFLOAT;
	case SPV_REFLECT_FORMAT_R64G64B64_UINT:
		return VK_FORMAT_R64G64B64_UINT;
	case SPV_REFLECT_FORMAT_R64G64B64_SINT:
		return VK_FORMAT_R64G64B64_SINT;
	case SPV_REFLECT_FORMAT_R64G64B64_SFLOAT:
		return VK_FORMAT_R64G64B64_SFLOAT;
	case SPV_REFLECT_FORMAT_R64G64B64A64_UINT:
		return VK_FORMAT_R64G64B64A64_UINT;
	case SPV_REFLECT_FORMAT_R64G64B64A64_SINT:
		return VK_FORMAT_R64G64B64A64_SINT;
	case SPV_REFLECT_FORMAT_R64G64B64A64_SFLOAT:
		return VK_FORMAT_R64G64B64A64_SFLOAT;
	}
	return VK_FORMAT_UNDEFINED;
}

void ShaderVulkanReflection::setupVertexInput(const SpvReflectInterfaceVariable* a_variable)
{
	m_optVertexAttribInput = VkVertexInputAttributeDescription{
		.location = a_variable->location,
		.binding = 0,
		.format = convert(a_variable->format),
		.offset = 0
	};
}

void setupComputeInput(const SpvReflectInterfaceVariable* a_variable)
{
	//
}

void ShaderVulkanReflection::setupInputBindings()
{
	std::vector<SpvReflectInterfaceVariable*> bindingInReflect;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateInputVariables, bindingInReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderReflectModule))
	{
		// todo
	}

	if (!bindingInReflect.empty())
	{
		if (m_shaderStage == VK_SHADER_STAGE_VERTEX_BIT)
		{
			VkPipelineVertexInputStateCreateInfo input = createPipelineVertexInputState();
			for (auto pBindingReflect : bindingInReflect)
			{
				if (pBindingReflect->name == nullptr || !std::string(pBindingReflect->name).empty() && pBindingReflect->built_in < 0)
				{
					//
				}
			}
		}
		else
		{
			// todo
			for (auto pBindingReflect : bindingInReflect)
			{
				if (pBindingReflect->name == nullptr || !std::string(pBindingReflect->name).empty() && pBindingReflect->built_in < 0)
				{
					//
				}
			}
		}

		
	}
}

void ShaderVulkanReflection::setupOutputBindings()
{
	std::vector<SpvReflectInterfaceVariable*> bindingOutReflect;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateOutputVariables, bindingOutReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderReflectModule))
	{
		// todo
	}

	if (!bindingOutReflect.empty())
	{
		for (auto pBindingReflect : bindingOutReflect)
		{
			if (pBindingReflect->name == nullptr || !std::string(pBindingReflect->name).empty() && pBindingReflect->built_in < 0)
			{
				//
			}
		}
	}
}

void ShaderVulkanReflection::setupUniformBinding()
{
	std::vector<SpvReflectDescriptorBinding*> bindingReflect;// (bindCount);
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumerateDescriptorBindings, bindingReflect, SPV_REFLECT_RESULT_SUCCESS, &m_shaderReflectModule))
	{
		// todo
	}

	if (!bindingReflect.empty())
	{

		for (auto pBindingReflect : bindingReflect)
		{
			if (pBindingReflect->name == nullptr || !std::string(pBindingReflect->name).empty())
			{
				m_uniformBindings.emplace_back(initDescriptorSetLayoutBinding(
					convert(pBindingReflect->descriptor_type), m_shaderStage, pBindingReflect->binding, pBindingReflect->count
				));
			}
		}
	}
}

void ShaderVulkanReflection::setupPushConstants()
{
	std::vector<SpvReflectBlockVariable*> pushConst;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&spvReflectEnumeratePushConstantBlocks, pushConst, SPV_REFLECT_RESULT_SUCCESS, &m_shaderReflectModule))
	{
		// todo
	}

	if (!pushConst.empty())
	{

		for (auto pBindingReflect : pushConst)
		{
			if (pBindingReflect->name == nullptr || !std::string(pBindingReflect->name).empty())
			{

				VkPushConstantRange pushConstant{
					.stageFlags = static_cast<VkShaderStageFlags>(m_shaderStage),
					.offset = 0,
					.size = pBindingReflect->size
				};
			}
		}
	}
}

ShaderVulkanReflection::ShaderVulkanReflection(VkDevice a_device, const Binary& a_data, const ShaderDescription& a_description) :
	m_shaderStage{ a_description.shaderStage }
{
	if (SPV_REFLECT_RESULT_SUCCESS != spvReflectCreateShaderModule(
		a_data.size(), a_data.data(), &m_shaderReflectModule))
	{
		// todo error
	}

	
	if (VkShaderModuleCreateInfo moduleCreateInfo = initShaderModuleCreateInfo(a_data); 
		VK_SUCCESS != vkCreateShaderModule(a_device, &moduleCreateInfo, nullptr, &m_shaderModule))
	{
		// todo error
	}

	m_stageCreateInfo = initShaderStageCreateInfo(m_shaderStage, m_shaderModule);

	switch (m_shaderStage)
	{
	case VK_SHADER_STAGE_VERTEX_BIT:
	case VK_SHADER_STAGE_COMPUTE_BIT:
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
	spvReflectDestroyShaderModule(&m_shaderReflectModule);
}