#pragma once
/***********************************************
* @headerfile ShaderDataDescription.h
* @date 15 / 11 / 2026
* @author Roomain
************************************************/
#include "BinaryData.h"
#include <vulkan/vulkan_core.h>

struct ShaderDescription : DataDescription
{
	VkShaderStageFlagBits shaderStage = VK_SHADER_STAGE_ALL;	/*!< shader stage*/
	std::array<char, MAX_NAME_SIZE> entryName;					/*!< shader entry name*/	
	unsigned short count = 1;									/*!< number of shaders for current file*/

	ShaderDescription() : DataDescription{}
	{
		memset(entryName.data(), 0, entryName.size());
	}
};
