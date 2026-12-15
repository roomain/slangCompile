#pragma once
/***********************************************
* @headerfile BinaryData.h
* @date 11 / 11 / 2026
* @author Roomain
************************************************/
#include <array>
#include <vector>
#include <fstream>
#include <functional>
#include <cstring>

static constexpr size_t MAX_NAME_SIZE = 64; /*!< max size for name*/

/*@brief description of chunk*/
struct DataDescription
{
	bool isFirst = true;							/*!< indicate if it's the first multiple data with same name */
	uint32_t crc = 0;								/*!< crc to detect modifications*/
	std::array<char, MAX_NAME_SIZE> dataName;		/*!< name of chunck*/
	size_t dataOffset = 0;							/*!< offset of chunck in file*/
	size_t dataSize = 0;							/*!< data size*/
	DataDescription()
	{
		std::memset(dataName.data(), 0, dataName.size());
	}
};

using Binary = std::vector<char>;

/*@brief serialize data description*/
template <typename Desc> requires std::is_base_of_v<DataDescription, Desc>
using SerializerFun = std::function<void(std::ofstream& , const Desc&)>;

/*@brief deserialize data description*/
template <typename Desc> requires std::is_base_of_v<DataDescription, Desc>
using DeserializerFun = std::function<Desc(std::ifstream&)>;

/*@brief binary file codec*/
template <typename Desc> requires std::is_base_of_v<DataDescription, Desc>
struct BinaryCodec
{
	SerializerFun<Desc> encode;
	DeserializerFun<Desc> decode;
};