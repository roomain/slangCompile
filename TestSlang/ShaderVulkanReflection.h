#pragma once
/***********************************************
* @headerfile ShaderVulkanReflection.h
* @date 01 / 12 / 2026
* @author Roomain
************************************************/
#include <vector>
#include <string>
#include <optional>
#include <vulkan/vulkan.hpp>
#include "spirv_reflect.h"
#include "BinaryData.h"

struct ShaderDescription;


class ShaderVulkanReflection
{
private:
	SpvReflectShaderModule m_shaderModule;
	VkShaderStageFlagBits m_shaderStage;
	std::optional<VkPipelineVertexInputStateCreateInfo> m_optVertexInput;	/*!< vertex input*/
	std::vector<VkDescriptorSetLayoutBinding> m_uniformBindings;			/*!< uniform bindings*/
	std::optional<VkPushConstantRange> m_optPushConstant;					/*!< push constant*/
	std::optional<VkPipelineColorBlendStateCreateInfo> m_optFragOutput;		/*!< fagment shader output*/

	void setupInputBindings();
	void setupOutputBindings();
	void setupUniformBinding();
	void setupPushConstants();

public:
	ShaderVulkanReflection() = delete;
	explicit ShaderVulkanReflection(const Binary& a_data, const ShaderDescription& a_description);
	~ShaderVulkanReflection();
	[[nodiscard]] constexpr VkShaderStageFlagBits shaderStage()const
	{
		return m_shaderStage;
	}

	[[nodiscard]] inline const std::optional<VkPipelineVertexInputStateCreateInfo>& vertexInput()const
	{
		return m_optVertexInput;
	}
	
	[[nodiscard]] inline const std::vector<VkDescriptorSetLayoutBinding>& uniformBindings()const
	{
		return m_uniformBindings;
	}

	[[nodiscard]] inline const std::optional<VkPushConstantRange>& pushConstant()const
	{
		return m_optPushConstant;
	}

	[[nodiscard]] inline const std::optional<VkPipelineColorBlendStateCreateInfo>& fragmentOutput()const
	{
		return m_optFragOutput;
	}
};
