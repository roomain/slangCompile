#include <iostream>
#include <ranges>
#include <vector>
#include <functional>
#include <type_traits>
#include "ReflectionDisplay.h"
#include "ShaderDataDescription.h"
#include "enumerate.h"
#include "spirv_reflect.h"

#pragma region TO STRING
// to string function
[[nodiscard]] std::string to_string(const SpvReflectDescriptorType a_descriptor_type)
{
	switch (a_descriptor_type)
	{
	case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE";
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE";
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER";
	case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC";
	case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC";
	case SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT";
	case SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR";
	case SPV_REFLECT_DESCRIPTOR_TYPE_TENSOR_ARM:
		return "SPV_REFLECT_DESCRIPTOR_TYPE_TENSOR_ARM";
	}
	return "";
}

[[nodiscard]] std::string to_string(const SpvReflectFormat format)
{
	switch (format)
	{
	case SPV_REFLECT_FORMAT_UNDEFINED:
		return "SPV_REFLECT_FORMAT_UNDEFINED";
	case SPV_REFLECT_FORMAT_R16_UINT:
		return "SPV_REFLECT_FORMAT_R16_UINT";
	case SPV_REFLECT_FORMAT_R16_SINT:
		return "SPV_REFLECT_FORMAT_R16_SINT";
	case SPV_REFLECT_FORMAT_R16_SFLOAT:
		return "SPV_REFLECT_FORMAT_R16_SFLOAT";
	case SPV_REFLECT_FORMAT_R16G16_UINT:
		return "SPV_REFLECT_FORMAT_R16G16_UINT";
	case SPV_REFLECT_FORMAT_R16G16_SINT:
		return "SPV_REFLECT_FORMAT_R16G16_SINT";
	case SPV_REFLECT_FORMAT_R16G16_SFLOAT:
		return "SPV_REFLECT_FORMAT_R16G16_SFLOAT";
	case SPV_REFLECT_FORMAT_R16G16B16_UINT:
		return "SPV_REFLECT_FORMAT_R16G16B16_UINT";
	case SPV_REFLECT_FORMAT_R16G16B16_SINT:
		return "SPV_REFLECT_FORMAT_R16G16B16_SINT";
	case SPV_REFLECT_FORMAT_R16G16B16_SFLOAT:
		return "SPV_REFLECT_FORMAT_R16G16B16_SFLOAT";
	case SPV_REFLECT_FORMAT_R16G16B16A16_UINT:
		return "SPV_REFLECT_FORMAT_R16G16B16A16_UINT";
	case SPV_REFLECT_FORMAT_R16G16B16A16_SINT:
		return "SPV_REFLECT_FORMAT_R16G16B16A16_SINT";
	case SPV_REFLECT_FORMAT_R16G16B16A16_SFLOAT:
		return "SPV_REFLECT_FORMAT_R16G16B16A16_SFLOAT";
	case SPV_REFLECT_FORMAT_R32_UINT:
		return "SPV_REFLECT_FORMAT_R32_UINT";
	case SPV_REFLECT_FORMAT_R32_SINT:
		return "SPV_REFLECT_FORMAT_R32_SINT";
	case SPV_REFLECT_FORMAT_R32_SFLOAT:
		return "SPV_REFLECT_FORMAT_R32_SFLOAT";
	case SPV_REFLECT_FORMAT_R32G32_UINT:
		return "SPV_REFLECT_FORMAT_R32G32_UINT";
	case SPV_REFLECT_FORMAT_R32G32_SINT:
		return "SPV_REFLECT_FORMAT_R32G32_SINT";
	case SPV_REFLECT_FORMAT_R32G32_SFLOAT:
		return "SPV_REFLECT_FORMAT_R32G32_SFLOAT";
	case SPV_REFLECT_FORMAT_R32G32B32_UINT:
		return "SPV_REFLECT_FORMAT_R32G32B32_UINT";
	case SPV_REFLECT_FORMAT_R32G32B32_SINT:
		return "SPV_REFLECT_FORMAT_R32G32B32_SINT";
	case SPV_REFLECT_FORMAT_R32G32B32_SFLOAT:
		return "SPV_REFLECT_FORMAT_R32G32B32_SFLOAT";
	case SPV_REFLECT_FORMAT_R32G32B32A32_UINT:
		return "SPV_REFLECT_FORMAT_R32G32B32A32_UINT";
	case SPV_REFLECT_FORMAT_R32G32B32A32_SINT:
		return "SPV_REFLECT_FORMAT_R32G32B32A32_SINT";
	case SPV_REFLECT_FORMAT_R32G32B32A32_SFLOAT:
		return "SPV_REFLECT_FORMAT_R32G32B32A32_SFLOAT";
	case SPV_REFLECT_FORMAT_R64_UINT:
		return "SPV_REFLECT_FORMAT_R64_UINT";
	case SPV_REFLECT_FORMAT_R64_SINT:
		return "SPV_REFLECT_FORMAT_R64_SINT";
	case SPV_REFLECT_FORMAT_R64_SFLOAT:
		return "SPV_REFLECT_FORMAT_R64_SFLOAT";
	case SPV_REFLECT_FORMAT_R64G64_UINT:
		return "SPV_REFLECT_FORMAT_R64G64_UINT";
	case SPV_REFLECT_FORMAT_R64G64_SINT:
		return "SPV_REFLECT_FORMAT_R64G64_SINT";
	case SPV_REFLECT_FORMAT_R64G64_SFLOAT:
		return "SPV_REFLECT_FORMAT_R64G64_SFLOAT";
	case SPV_REFLECT_FORMAT_R64G64B64_UINT:
		return "SPV_REFLECT_FORMAT_R64G64B64_UINT";
	case SPV_REFLECT_FORMAT_R64G64B64_SINT:
		return "SPV_REFLECT_FORMAT_R64G64B64_SINT";
	case SPV_REFLECT_FORMAT_R64G64B64_SFLOAT:
		return "SPV_REFLECT_FORMAT_R64G64B64_SFLOAT";
	case SPV_REFLECT_FORMAT_R64G64B64A64_UINT:
		return "SPV_REFLECT_FORMAT_R64G64B64A64_UINT";
	case SPV_REFLECT_FORMAT_R64G64B64A64_SINT:
		return "SPV_REFLECT_FORMAT_R64G64B64A64_SINT";
	case SPV_REFLECT_FORMAT_R64G64B64A64_SFLOAT:
		return "SPV_REFLECT_FORMAT_R64G64B64A64_SFLOAT";
	}
	return "";
}

[[nodiscard]] std::string to_string(const SpvReflectResourceType a_resource_type)
{
	std::string display;
	if ((a_resource_type & SPV_REFLECT_RESOURCE_FLAG_UNDEFINED) == SPV_REFLECT_RESOURCE_FLAG_UNDEFINED)
	{
		display = "SPV_REFLECT_RESOURCE_FLAG_UNDEFINED";
	}

	if ((a_resource_type & SPV_REFLECT_RESOURCE_FLAG_SAMPLER) == SPV_REFLECT_RESOURCE_FLAG_SAMPLER)
	{
		if (!display.empty())
			display += " | ";
		display += "SPV_REFLECT_RESOURCE_FLAG_SAMPLER";
	}


	if ((a_resource_type & SPV_REFLECT_RESOURCE_FLAG_CBV) == SPV_REFLECT_RESOURCE_FLAG_CBV)
	{
		if (!display.empty())
			display += " | ";
		display += "SPV_REFLECT_RESOURCE_FLAG_CBV";
	}


	if ((a_resource_type & SPV_REFLECT_RESOURCE_FLAG_SRV) == SPV_REFLECT_RESOURCE_FLAG_SRV)
	{
		if (!display.empty())
			display += " | ";
		display += "SPV_REFLECT_RESOURCE_FLAG_SRV";
	}


	if ((a_resource_type & SPV_REFLECT_RESOURCE_FLAG_UAV) == SPV_REFLECT_RESOURCE_FLAG_UAV)
	{
		if (!display.empty())
			display += " | ";
		display += "SPV_REFLECT_RESOURCE_FLAG_UAV";
	}

	return display;
}



[[nodiscard]] std::string to_string(const SpvStorageClass a_storage)
{
	switch (a_storage)
	{
		case SpvStorageClassUniformConstant:
			return "SpvStorageClassUniformConstant";
		case SpvStorageClassInput:
			return "SpvStorageClassInput";
		case SpvStorageClassUniform:
			return "SpvStorageClassUniform";
		case SpvStorageClassOutput:
			return "SpvStorageClassOutput";
		case SpvStorageClassWorkgroup:
			return "SpvStorageClassWorkgroup";
		case SpvStorageClassCrossWorkgroup:
			return "SpvStorageClassCrossWorkgroup";
		case SpvStorageClassPrivate:
			return "SpvStorageClassPrivate";
		case SpvStorageClassFunction:
			return "SpvStorageClassFunction";
		case SpvStorageClassGeneric:
			return "SpvStorageClassGeneric";
		case SpvStorageClassPushConstant:
			return "SpvStorageClassPushConstant";
		case SpvStorageClassAtomicCounter:
			return "SpvStorageClassAtomicCounter";
		case SpvStorageClassImage:
			return "SpvStorageClassImage";
		case SpvStorageClassStorageBuffer:
			return "SpvStorageClassStorageBuffer";
		case SpvStorageClassTileImageEXT:
			return "SpvStorageClassTileImageEXT";
		case SpvStorageClassTileAttachmentQCOM:
			return "SpvStorageClassTileAttachmentQCOM";
		case SpvStorageClassNodePayloadAMDX:
			return "SpvStorageClassNodePayloadAMDX";
		case SpvStorageClassCallableDataKHR:
			return "SpvStorageClassCallableDataKHR";
		case SpvStorageClassIncomingCallableDataKHR:
			return "SpvStorageClassIncomingCallableDataKHR";
		case SpvStorageClassRayPayloadKHR:
			return "SpvStorageClassRayPayloadKHR";
		case SpvStorageClassHitAttributeKHR:
			return "SpvStorageClassHitAttributeKHR";
		case SpvStorageClassIncomingRayPayloadKHR:
			return "SpvStorageClassIncomingRayPayloadKHR";
		case SpvStorageClassShaderRecordBufferKHR:
			return "SpvStorageClassShaderRecordBufferKHR";
		case SpvStorageClassPhysicalStorageBuffer:
			return "SpvStorageClassPhysicalStorageBuffer";
		case SpvStorageClassHitObjectAttributeNV:
			return "SpvStorageClassHitObjectAttributeNV";
		case SpvStorageClassTaskPayloadWorkgroupEXT:
			return "SpvStorageClassTaskPayloadWorkgroupEXT";
		case SpvStorageClassHitObjectAttributeEXT:
			return "SpvStorageClassHitObjectAttributeEXT";
		case SpvStorageClassCodeSectionINTEL:
			return "SpvStorageClassCodeSectionINTEL";
		case SpvStorageClassDeviceOnlyALTERA:
			return "SpvStorageClassDeviceOnlyALTERA";
		case SpvStorageClassHostOnlyALTERA:
			return "SpvStorageClassHostOnlyALTERA";
	}
	return "";
}

[[nodiscard]] std::string to_string(const SpvReflectDecorationFlagBits a_decoration)
{
	switch (a_decoration)
	{
	case SPV_REFLECT_DECORATION_NONE:
		return "SPV_REFLECT_DECORATION_NONE";
	case SPV_REFLECT_DECORATION_BLOCK:
		return "SPV_REFLECT_DECORATION_BLOCK";
	case SPV_REFLECT_DECORATION_BUFFER_BLOCK:
		return "SPV_REFLECT_DECORATION_BUFFER_BLOCK";
	case SPV_REFLECT_DECORATION_ROW_MAJOR:
		return "SPV_REFLECT_DECORATION_ROW_MAJOR";
	case SPV_REFLECT_DECORATION_COLUMN_MAJOR:
		return "SPV_REFLECT_DECORATION_COLUMN_MAJOR";
	case SPV_REFLECT_DECORATION_BUILT_IN:
		return "SPV_REFLECT_DECORATION_BUILT_IN";
	case SPV_REFLECT_DECORATION_NOPERSPECTIVE:
		return "SPV_REFLECT_DECORATION_NOPERSPECTIVE";
	case SPV_REFLECT_DECORATION_FLAT:
		return "SPV_REFLECT_DECORATION_FLAT";
	case SPV_REFLECT_DECORATION_NON_WRITABLE:
		return "SPV_REFLECT_DECORATION_NON_WRITABLE";
	case SPV_REFLECT_DECORATION_RELAXED_PRECISION:
		return "SPV_REFLECT_DECORATION_RELAXED_PRECISION";
	case SPV_REFLECT_DECORATION_NON_READABLE:
		return "SPV_REFLECT_DECORATION_NON_READABLE";
	case SPV_REFLECT_DECORATION_PATCH:
		return "SPV_REFLECT_DECORATION_PATCH";
	case SPV_REFLECT_DECORATION_PER_VERTEX:
		return "SPV_REFLECT_DECORATION_PER_VERTEX";
	case SPV_REFLECT_DECORATION_PER_TASK:
		return "SPV_REFLECT_DECORATION_PER_TASK";
	case SPV_REFLECT_DECORATION_WEIGHT_TEXTURE:
		return "SPV_REFLECT_DECORATION_WEIGHT_TEXTURE";
	case SPV_REFLECT_DECORATION_BLOCK_MATCH_TEXTURE:
		return "SPV_REFLECT_DECORATION_BLOCK_MATCH_TEXTURE";
	}
	return "";
}


template<typename Flag, typename FlagBit> 
void addFlag(const Flag a_flag, const FlagBit a_bit, std::string& a_flagStr)
{
	if ((a_flag & a_bit) == a_bit)
		a_flagStr = a_flagStr.empty() ? to_string(a_bit): a_flagStr + " | " + to_string(a_bit);
}

[[nodiscard]] std::string decorationFlags(const SpvReflectDecorationFlags a_flags)
{
	std::string flagStr;
	addFlag(a_flags, SPV_REFLECT_DECORATION_NONE, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_BLOCK, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_BUFFER_BLOCK, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_ROW_MAJOR, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_COLUMN_MAJOR, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_BUILT_IN, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_NOPERSPECTIVE, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_FLAT, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_NON_WRITABLE, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_RELAXED_PRECISION, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_NON_READABLE, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_PATCH, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_PER_VERTEX, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_PER_TASK, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_WEIGHT_TEXTURE, flagStr);
	addFlag(a_flags, SPV_REFLECT_DECORATION_BLOCK_MATCH_TEXTURE, flagStr);
	return flagStr;
}

[[nodiscard]] std::string to_string(const SpvReflectVariableFlagBits a_flagBit)
{
	switch (a_flagBit)
	{
	case SPV_REFLECT_VARIABLE_FLAGS_NONE:
		return "SPV_REFLECT_VARIABLE_FLAGS_NONE";
	case SPV_REFLECT_VARIABLE_FLAGS_UNUSED:
		return "SPV_REFLECT_VARIABLE_FLAGS_UNUSED";
	case SPV_REFLECT_VARIABLE_FLAGS_PHYSICAL_POINTER_COPY:
		return "SPV_REFLECT_VARIABLE_FLAGS_PHYSICAL_POINTER_COPY";
	}
	return "";
}

[[nodiscard]] std::string reflectFlags(const SpvReflectVariableFlags a_flags)
{
	std::string flagStr;
	addFlag(a_flags, SPV_REFLECT_VARIABLE_FLAGS_NONE, flagStr);
	addFlag(a_flags, SPV_REFLECT_VARIABLE_FLAGS_UNUSED, flagStr);
	addFlag(a_flags, SPV_REFLECT_VARIABLE_FLAGS_PHYSICAL_POINTER_COPY, flagStr);
	return flagStr;
}



[[nodiscard]] std::string to_string(const SpvReflectTypeFlagBits a_flagBit)
{
	switch (a_flagBit)
	{
	case SPV_REFLECT_TYPE_FLAG_UNDEFINED:
		return "SPV_REFLECT_TYPE_FLAG_UNDEFINED";
	case SPV_REFLECT_TYPE_FLAG_VOID:
		return "SPV_REFLECT_TYPE_FLAG_VOID";
	case SPV_REFLECT_TYPE_FLAG_BOOL:
		return "SPV_REFLECT_TYPE_FLAG_BOOL";
	case SPV_REFLECT_TYPE_FLAG_INT:
		return "SPV_REFLECT_TYPE_FLAG_INT";
	case SPV_REFLECT_TYPE_FLAG_FLOAT:
		return "SPV_REFLECT_TYPE_FLAG_FLOAT";
	case SPV_REFLECT_TYPE_FLAG_VECTOR:
		return "SPV_REFLECT_TYPE_FLAG_VECTOR";
	case SPV_REFLECT_TYPE_FLAG_MATRIX:
		return "SPV_REFLECT_TYPE_FLAG_MATRIX";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_IMAGE:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_IMAGE";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLER:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLER";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLED_IMAGE:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLED_IMAGE";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_BLOCK:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_BLOCK";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_ACCELERATION_STRUCTURE:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_ACCELERATION_STRUCTURE";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_TENSOR_ARM:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_TENSOR_ARM";
	case SPV_REFLECT_TYPE_FLAG_EXTERNAL_MASK:
		return "SPV_REFLECT_TYPE_FLAG_EXTERNAL_MASK";
	case SPV_REFLECT_TYPE_FLAG_STRUCT:
		return "SPV_REFLECT_TYPE_FLAG_STRUCT";
	case SPV_REFLECT_TYPE_FLAG_ARRAY:
		return "SPV_REFLECT_TYPE_FLAG_ARRAY";
	case SPV_REFLECT_TYPE_FLAG_REF:
		return "SPV_REFLECT_TYPE_FLAG_REF";
	}
	return "";
}

[[nodiscard]] std::string typeFlags(const SpvReflectTypeFlags a_flags)
{
	std::string flagStr;
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_UNDEFINED, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_VOID, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_BOOL, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_INT, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_FLOAT, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_VECTOR, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_MATRIX, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_IMAGE, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLER, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_SAMPLED_IMAGE, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_BLOCK, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_ACCELERATION_STRUCTURE, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_TENSOR_ARM, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_EXTERNAL_MASK, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_STRUCT, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_ARRAY, flagStr);
	addFlag(a_flags, SPV_REFLECT_TYPE_FLAG_REF, flagStr);
	return flagStr;
}

[[nodiscard]] std::string to_string(const SpvDim a_dim)
{
	switch (a_dim)
	{
	case SpvDim1D:
		return "SpvDim1D";
	case SpvDim2D:
		return "SpvDim2D";
	case SpvDim3D:
		return "SpvDim3D";
	case SpvDimCube:
		return "SpvDimCube";
	case SpvDimRect:
		return "SpvDimRect";
	case SpvDimBuffer:
		return "SpvDimBuffer";
	case SpvDimSubpassData:
		return "SpvDimSubpassData";
	case SpvDimTileImageDataEXT:
		return "SpvDimTileImageDataEXT";
	}
	return "";
}

[[nodiscard]] std::string to_string(const SpvImageFormat a_format)
{
	switch (a_format)
	{
		case SpvImageFormatUnknown:
			return "SpvImageFormatUnknown";
		case SpvImageFormatRgba32f:
			return "SpvImageFormatRgba32f";
		case SpvImageFormatRgba16f:
			return "SpvImageFormatRgba16f";
		case SpvImageFormatR32f:
			return "SpvImageFormatR32f";
		case SpvImageFormatRgba8:
			return "SpvImageFormatRgba8";
		case SpvImageFormatRgba8Snorm:
			return "SpvImageFormatRgba8Snorm";
		case SpvImageFormatRg32f:
			return "SpvImageFormatRg32f";
		case SpvImageFormatRg16f:
			return "SpvImageFormatRg16f";
		case SpvImageFormatR11fG11fB10f:
			return "SpvImageFormatR11fG11fB10f";
		case SpvImageFormatR16f:
			return "SpvImageFormatR16f";
		case SpvImageFormatRgba16:
			return "SpvImageFormatRgba16";
		case SpvImageFormatRgb10A2:
			return "SpvImageFormatRgb10A2";
		case SpvImageFormatRg16:
			return "SpvImageFormatRg16";
		case SpvImageFormatRg8:
			return "SpvImageFormatRg8";
		case SpvImageFormatR16:
			return "SpvImageFormatR16";
		case SpvImageFormatR8:
			return "SpvImageFormatR8";
		case SpvImageFormatRgba16Snorm:
			return "SpvImageFormatRgba16Snorm";
		case SpvImageFormatRg16Snorm:
			return "SpvImageFormatRg16Snorm";
		case SpvImageFormatRg8Snorm:
			return "SpvImageFormatRg8Snorm";
		case SpvImageFormatR16Snorm:
			return "SpvImageFormatR16Snorm";
		case SpvImageFormatR8Snorm:
			return "SpvImageFormatR8Snorm";
		case SpvImageFormatRgba32i:
			return "SpvImageFormatRgba32i";
		case SpvImageFormatRgba16i:
			return "SpvImageFormatRgba16i";
		case SpvImageFormatRgba8i:
			return "SpvImageFormatRgba8i";
		case SpvImageFormatR32i:
			return "SpvImageFormatR32i";
		case SpvImageFormatRg32i:
			return "SpvImageFormatRg32i";
		case SpvImageFormatRg16i:
			return "SpvImageFormatRg16i";
		case SpvImageFormatRg8i:
			return "SpvImageFormatRg8i";
		case SpvImageFormatR16i:
			return "SpvImageFormatR16i";
		case SpvImageFormatR8i:
			return "SpvImageFormatR8i";
		case SpvImageFormatRgba32ui:
			return "SpvImageFormatRgba32ui";
		case SpvImageFormatRgba16ui:
			return "SpvImageFormatRgba16ui";
		case SpvImageFormatRgba8ui:
			return "SpvImageFormatRgba8ui";
		case SpvImageFormatR32ui:
			return "SpvImageFormatR32ui";
		case SpvImageFormatRgb10a2ui:
			return "SpvImageFormatRgb10a2ui";
		case SpvImageFormatRg32ui:
			return "SpvImageFormatRg32ui";
		case SpvImageFormatRg16ui:
			return "SpvImageFormatRg16ui";
		case SpvImageFormatRg8ui:
			return "SpvImageFormatRg8ui";
		case SpvImageFormatR16ui:
			return "SpvImageFormatR16ui";
		case SpvImageFormatR8ui:
			return "SpvImageFormatR8ui";
		case SpvImageFormatR64ui:
			return "SpvImageFormatR64ui";
		case SpvImageFormatR64i:
			return "SpvImageFormatR64i";
	}
	return "";
}

[[nodiscard]] std::string to_string(const VkShaderStageFlagBits a_type)
{
	switch (a_type)
	{
	case VK_SHADER_STAGE_VERTEX_BIT:
		return "VK_SHADER_STAGE_VERTEX_BIT";
	case VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT:
		return "VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT";
	case VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT:
		return "VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT";
	case VK_SHADER_STAGE_GEOMETRY_BIT:
		return "VK_SHADER_STAGE_GEOMETRY_BIT";
	case VK_SHADER_STAGE_FRAGMENT_BIT:
		return "VK_SHADER_STAGE_FRAGMENT_BIT";
	case VK_SHADER_STAGE_COMPUTE_BIT:
		return "VK_SHADER_STAGE_COMPUTE_BIT";
	case VK_SHADER_STAGE_ALL_GRAPHICS:
		return "VK_SHADER_STAGE_ALL_GRAPHICS";
	case VK_SHADER_STAGE_ALL:
		return "VK_SHADER_STAGE_ALL";
	case VK_SHADER_STAGE_RAYGEN_BIT_KHR:
		return "VK_SHADER_STAGE_RAYGEN_BIT_KHR";
	case VK_SHADER_STAGE_ANY_HIT_BIT_KHR:
		return "VK_SHADER_STAGE_ANY_HIT_BIT_KHR";
	case VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR:
		return "VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR";
	case VK_SHADER_STAGE_MISS_BIT_KHR:
		return "VK_SHADER_STAGE_MISS_BIT_KHR";
	case VK_SHADER_STAGE_INTERSECTION_BIT_KHR:
		return "VK_SHADER_STAGE_INTERSECTION_BIT_KHR";
	case VK_SHADER_STAGE_CALLABLE_BIT_KHR:
		return "VK_SHADER_STAGE_CALLABLE_BIT_KHR";
	case VK_SHADER_STAGE_TASK_BIT_EXT:
		return "VK_SHADER_STAGE_TASK_BIT_EXT";
	case VK_SHADER_STAGE_MESH_BIT_EXT:
		return "VK_SHADER_STAGE_MESH_BIT_EXT";
	case VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI:
		return "VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI";
	case VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI:
		return "VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI";
	}
	return "";
}

#pragma endregion

#pragma region TOOLS

[[nodiscard]] std::string indent(const int a_indent)
{
	return std::string(a_indent, '\t');
}

#pragma endregion

void display(int a_indent, const SpvReflectNumericTraits& a_traits)
{
	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	if (a_traits.scalar.width > 0)
	{
		std::cout << indent(a_indent) << "Scalar width: " << a_traits.scalar.width << "\n";
		std::cout << indent(a_indent) << "Scalar signedness: " << a_traits.scalar.signedness << "\n";
	}

	if (a_traits.vector.component_count > 0)
	{
		std::cout << indent(a_indent) << "Vector size: " << a_traits.vector.component_count << "\n";
	}


	if (a_traits.matrix.column_count > 0)
	{
		std::cout << indent(a_indent) << "Matrix column count: " << a_traits.matrix.column_count << "\n";
		std::cout << indent(a_indent) << "Matrix row count: " << a_traits.matrix.row_count << "\n";
		std::cout << indent(a_indent) << "Matrix stride (in bytes): " << a_traits.matrix.stride << "\n";
	}

	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}


void display(int a_indent, const SpvReflectArrayTraits& a_traits)
{
	std::cout << indent(a_indent) << "{\n";
	a_indent++;

	std::cout << indent(a_indent) << "Dim count: " << a_traits.dims_count << "\n";
	std::cout << indent(a_indent) << "Stride (in bytes): " << a_traits.stride << "\n";

	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}


void display(int a_indent, const SpvReflectImageTraits& a_traits)
{
	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	std::cout << indent(a_indent) << "Dim: " << a_traits.dim << "\n";
	std::cout << indent(a_indent) << "Depth: " << a_traits.depth << "\n";
	std::cout << indent(a_indent) << "Arrayed: " << a_traits.arrayed << "\n";
	std::cout << indent(a_indent) << "Multisampled: " << a_traits.ms << "\n";
	std::cout << indent(a_indent) << "Sampled: " << a_traits.sampled << "\n";
	std::cout << indent(a_indent) << "Image format: " << to_string(a_traits.image_format) << "\n";
	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}

void display(int a_indent, const SpvReflectTypeDescription::Traits& a_traits)
{
	std::cout << indent(a_indent) << "Traits:\n";
	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	std::cout << indent(a_indent) << "Numeric:\n";
	display(a_indent, a_traits.numeric);

	std::cout << indent(a_indent) << "Image:\n";
	display(a_indent, a_traits.image);

	std::cout << indent(a_indent) << "Array:\n";
	display(a_indent, a_traits.array);

	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}

void display(int a_indent, const SpvReflectTypeDescription& a_desc)
{
	std::cout << indent(a_indent) << "Description:\n";
	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	if (a_desc.type_name)// has a name
		std::cout << indent(a_indent) << "type name: " << a_desc.type_name << "\n";

	std::cout << indent(a_indent) << "Id: " << a_desc.id << "\n";
	std::cout << indent(a_indent) << "Op: " << a_desc.op << "\n";

	if (a_desc.struct_member_name)// has a name
		std::cout << indent(a_indent) << "struc member name: " << a_desc.struct_member_name << "\n";

	if (a_desc.storage_class != -1)
	{
		std::cout << indent(a_indent) << "Storage class: " << a_desc.storage_class << "\n";
		std::cout << indent(a_indent) << "Type flags: " << typeFlags(a_desc.type_flags) << "\n";
		std::cout << indent(a_indent) << "Decoration flags: " << decorationFlags(a_desc.decoration_flags) << "\n";
	}

	if (a_desc.struct_type_description)
	{
		std::cout << indent(a_indent) << "Struct/Array:\n";
		display(a_indent, *a_desc.struct_type_description);
	}

	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}

void display(int a_indent, const SpvReflectInterfaceVariable& a_variable)
{
	if (a_variable.name)// has a name
		std::cout << indent(a_indent) << "Name: " << a_variable.name << "\n";

	if (a_variable.semantic)
		std::cout << indent(a_indent) << "Semantic: " << a_variable.semantic << "\n";

	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	std::cout << indent(a_indent) << "Spirv id: " << a_variable.spirv_id << "\n";
	std::cout << indent(a_indent) << "Location: " << a_variable.location << "\n";
	std::cout << indent(a_indent) << "Component: " << a_variable.component << "\n";
	std::cout << indent(a_indent) << "Storage class: " << to_string(a_variable.storage_class) << "\n";
	std::cout << indent(a_indent) << "Decoration flag: " << decorationFlags(a_variable.decoration_flags) << "\n";

	if (a_variable.built_in > -1)
	{
		std::cout << indent(a_indent) << "Build in: " << a_variable.built_in << "\n";
		std::cout << indent(a_indent) << "Numeric:\n";
		display(a_indent, a_variable.numeric);
		std::cout << indent(a_indent) << "Array:\n";
		display(a_indent, a_variable.array);
	}

	for (int index: std::views::iota(0, static_cast<int>(a_variable.member_count)))
		display(a_indent, a_variable.members[index]);

	if(a_variable.type_description)
		display(a_indent, *a_variable.type_description);

	a_indent--;
	std::cout << indent(a_indent) << "}\n";

}

void display(int a_indent, const SpvReflectBlockVariable& a_pushConst)
{
	if (a_pushConst.name)
		std::cout << indent(a_indent) << "Name: " << a_pushConst.name << "\n";

	std::cout << indent(a_indent) << "{\n";
	a_indent++;

	std::cout << indent(a_indent) << "Spirv id: " << a_pushConst.spirv_id << "\n";
	std::cout << indent(a_indent) << "Offset: " << a_pushConst.offset << "\n";
	std::cout << indent(a_indent) << "Absolute offset: " << a_pushConst.absolute_offset << "\n";
	std::cout << indent(a_indent) << "Size: " << a_pushConst.size << "\n";
	std::cout << indent(a_indent) << "Padded size: " << a_pushConst.padded_size << "\n";


	std::cout << indent(a_indent) << "Decoration flags: " << decorationFlags(a_pushConst.decoration_flags) << "\n";
	std::cout << indent(a_indent) << "Numeric:\n";
	display(a_indent, a_pushConst.numeric);
	std::cout << indent(a_indent) << "Array:\n";
	display(a_indent, a_pushConst.array);
	std::cout << indent(a_indent) << "Flags: " << reflectFlags(a_pushConst.flags) << "\n";

	for (int index: std::views::iota(0, static_cast<int>(a_pushConst.member_count)))
		display(a_indent, a_pushConst.members[index]);

	if(a_pushConst.type_description)
		display(a_indent, *a_pushConst.type_description);

	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}


void display(int a_indent, const SpvReflectBindingArrayTraits& a_traits)
{
	std::cout << indent(a_indent) << "{\n";
	a_indent++;
	std::cout << indent(a_indent) << "Dim: " << a_traits.dims_count << "\n";
	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}

void display(int a_indent, const SpvReflectDescriptorBinding& a_binding)
{
	if (a_binding.name)
		std::cout << indent(a_indent) << "Name: " << a_binding.name << "\n";

	std::cout << indent(a_indent) << "{\n";
	a_indent++;

	std::cout << indent(a_indent) << "Spirv id: " << a_binding.spirv_id << "\n";
	std::cout << indent(a_indent) << "Set: " << a_binding.set << "\n";
	std::cout << indent(a_indent) << "Binding: " << a_binding.binding << "\n";
	std::cout << indent(a_indent) << "Input index: " << a_binding.input_attachment_index << "\n";
	std::cout << indent(a_indent) << "Desc type: " << to_string(a_binding.descriptor_type) << "\n";
	std::cout << indent(a_indent) << "Resource type: " << to_string(a_binding.resource_type) << "\n";

	display(a_indent, a_binding.image);
	display(a_indent, a_binding.block);
	display(a_indent, a_binding.array);

	std::cout << indent(a_indent) << "Count: " << a_binding.count << "\n";
	std::cout << indent(a_indent) << "Accessed: " << a_binding.accessed << "\n";
	std::cout << indent(a_indent) << "UAV counter id: " << a_binding.uav_counter_id << "\n";

	if(a_binding.uav_counter_binding)
		display(a_indent, *a_binding.uav_counter_binding);


	if (a_binding.type_description)
		display(a_indent, *a_binding.type_description);

	std::cout << indent(a_indent) << "Decoration flags: " << decorationFlags(a_binding.decoration_flags) << "\n";



	a_indent--;
	std::cout << indent(a_indent) << "}\n";
}

template<typename Type, typename Enumerator = std::function<SpvReflectResult(const SpvReflectShaderModule*, uint32_t*, Type**)>>
void display(Enumerator& a_enumerator, const std::string& a_name, int a_indent, const SpvReflectShaderModule& a_reflectModule)
{
	std::vector<Type*> typeReflect;
	if (SPV_REFLECT_RESULT_SUCCESS != enumerateEx(&a_enumerator, typeReflect, SPV_REFLECT_RESULT_SUCCESS, &a_reflectModule))
		std::cerr << "Can't reflect get " << a_name << "\n";

	for (const auto reflectValue : typeReflect)
		display(a_indent, *reflectValue);
}

void reflectionDisplay(const Binary& a_data, const ShaderDescription& a_description)
{
	SpvReflectShaderModule reflectModule;
	if (SPV_REFLECT_RESULT_SUCCESS == spvReflectCreateShaderModule(a_data.size(), a_data.data(), &reflectModule))
	{
		std::cout << "Shader: " << std::string(a_description.dataName.data()) << "\n"; 
		std::cout << "Shader Type:" << to_string(a_description.shaderStage) << "\n";

		int a_indent = 0;
		// display input
		display<SpvReflectDescriptorBinding>(spvReflectEnumerateDescriptorBindings, "descriptor", a_indent, reflectModule);
		display<SpvReflectInterfaceVariable>(spvReflectEnumerateInputVariables, "input", a_indent, reflectModule);
		display<SpvReflectBlockVariable>(spvReflectEnumeratePushConstantBlocks, "push constant", a_indent, reflectModule);
		display<SpvReflectInterfaceVariable>(spvReflectEnumerateOutputVariables, "output", a_indent, reflectModule);
	}
	else
	{
		std::cerr << "Can't create shader module for " << std::string(a_description.dataName.data()) << "\n";
	}
}