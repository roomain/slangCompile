#pragma once
/***********************************************
* @headerfile BinaryFile.h
* @date 11 / 11 / 2026
* @author Roomain
************************************************/
#include <string>
#include <type_traits>
#include <fstream>

#include <vector>
#include <unordered_map>
#include <filesystem>
#include "BinaryData.h"
#include "crc_compute.h"

enum class DiffType
{
	diff_equal,
	diff_removed,
	diff_updated,
	diff_new
};

struct FileDiff
{
	DiffType type;					/*!< delta type*/
	size_t index;					/*!< index of description if exist*/
	uint32_t crc;
	std::filesystem::path filePath;	/*!< file path*/
};

class ComparisonInterface
{
public:
	virtual ~ComparisonInterface() = default;
	[[nodiscard]] virtual std::vector<FileDiff> compare(const FileCRCMap& a_crcFiles)const = 0;
};

/*Binary file*/
/*---------------------------------*/
/* version						   */
/*---------------------------------*/
/* Offset to metadata              */
/*---------------------------------*/
/*                                 */
/*     DATA                        */
/*                                 */
/*---------------------------------*/
/* Data Description                */
/*---------------------------------*/
/* Data Description                */
/*---------------------------------*/
/* Data Description                */
/*---------------------------------*/

/*@brief binary file containing compiled data*/
template<typename Description> requires std::is_base_of_v<DataDescription, Description>
class BinaryFile : public ComparisonInterface
{
protected:
	std::string m_filename;					/*!< filename*/
	size_t m_version = 0;					/*!< file version*/
	size_t m_metadataOffset = 0;			/*!< offset to metadata*/
	std::vector<Description> m_metadata;	/*!< data descriptions*/

public:
	BinaryFile() = delete;
	explicit BinaryFile(const std::string& a_filename) : m_filename{ a_filename } {}
	~BinaryFile()override = default;
	[[nodiscard]] constexpr size_t version()const { return m_version; }
	[[nodiscard]] inline const std::string& filename()const { return m_filename; }

	using const_iterator = std::vector<Description>::const_iterator;
	constexpr const_iterator cbegin()const { return m_metadata.cbegin(); }
	constexpr const_iterator cend()const { return m_metadata.cend(); }
	[[nodiscard]] constexpr size_t countMetadata() const noexcept { return m_metadata.size(); }
	[[nodiscard]] const Description& operator [] (const size_t& a_index)const { return m_metadata[a_index]; }
	[[nodiscard]] std::vector<FileDiff> compare(const FileCRCMap& a_crcFiles)const override
	{
		std::vector<FileDiff> diff;
		size_t descIndex = 0;
		FileCRCMap tempCrcMap = a_crcFiles;
		for (const auto& desc : m_metadata)
		{
			if (auto iter = tempCrcMap.find(std::string(desc.dataName.data())); iter != tempCrcMap.end())
			{
				if (desc.crc != iter->second.crc)
					diff.emplace_back(FileDiff{ DiffType::diff_updated, descIndex, iter->second.crc, iter->second.filePath });
				else
					diff.emplace_back(FileDiff{ DiffType::diff_equal, descIndex, iter->second.crc, iter->second.filePath });

				tempCrcMap.erase(iter);
			}
			else if(desc.isFirst)// if not the first then file is already treated
			{
				diff.emplace_back(FileDiff{ DiffType::diff_removed, descIndex });
			}
			++descIndex;
		}

		for(const auto& [name, info] : tempCrcMap)
			diff.emplace_back(FileDiff{ DiffType::diff_new, 0, info.crc, info.filePath });
		return diff;
	}
	[[nodiscard]] virtual bool isOpen()const = 0;
};


/*@brief Output binary file*/
template<typename Description> requires std::is_base_of_v<DataDescription, Description>
class OBinaryFile : public BinaryFile< Description>
{
private:
	std::ofstream m_output;						/*!< output file stream*/
	SerializerFun<Description> m_descSerializer;	/*!< description serializer*/

public:
	OBinaryFile() = delete;
	OBinaryFile(const std::string& a_filename, const size_t a_version, const SerializerFun<Description>& a_descSerializer) :
		BinaryFile<Description>(a_filename), m_descSerializer{ a_descSerializer }, m_output(a_filename, std::ios::binary)
	{
		this->m_version = a_version;
		m_output.write((char*)&this->m_version, sizeof(this->m_version));
		m_output.write((char*)&this->m_metadataOffset, sizeof(this->m_metadataOffset));
	}

	~OBinaryFile()
	{
		this->m_metadataOffset = m_output.tellp();
		m_output.seekp(sizeof(this->m_version), std::ios::beg);

		m_output.write(reinterpret_cast<const char*>(&this->m_metadataOffset), sizeof(size_t));
		m_output.seekp(0, std::ios::end);

		for (auto& desc : this->m_metadata)
			m_descSerializer(m_output, desc);

		m_output.flush();
		m_output.close();
	}
	
	[[nodiscard]] bool isOpen()const override{ return m_output.good(); }

	void write(const Binary& a_binData, const Description& a_desc)
	{
		this->m_metadata.emplace_back(a_desc);
		this->m_metadata.back().dataOffset = static_cast<size_t>(m_output.tellp());
		m_output.write(a_binData.data(), a_binData.size());
	}
};


/*@brief Input binary file*/
template<typename Description> requires std::is_base_of_v<DataDescription, Description>
class IBinaryFile : public BinaryFile<Description>
{
private:
	std::ifstream m_input;							/*!< input file stream*/
	DeserializerFun<Description> m_descDeserializer;	/*!< description deserializer*/

public:
	IBinaryFile() = delete;
	IBinaryFile(const std::string& a_filename, const DeserializerFun<Description>& a_descDeserial) :
		BinaryFile<Description>(a_filename), m_descDeserializer{ a_descDeserial },
		m_input(a_filename, std::ios::binary | std::ios::ate)
	{
		if (m_input.good())
		{
			
			if (auto filesize = m_input.tellg(); filesize > (sizeof(this->m_version) + sizeof(this->m_metadataOffset)))
			{
				m_input.seekg(0);
				m_input.read((char*)&this->m_version, sizeof(this->m_version));
				m_input.read((char*)&this->m_metadataOffset, sizeof(this->m_metadataOffset));

				m_input.seekg(this->m_metadataOffset, std::ios::beg);

				auto filePos = m_input.tellg();
				while (filePos < filesize && filePos != -1)
				{
					this->m_metadata.emplace_back(m_descDeserializer(m_input));
					filePos = m_input.tellg();
				}
			}
		}

	}

	~IBinaryFile()
	{
		m_input.close();
	}
	
	[[nodiscard]] bool isOpen()const override  { return m_input.good(); }

	[[nodiscard]]  inline Binary read(const size_t& a_index)
	{
		m_input.seekg(this->m_metadata[a_index].dataOffset, std::ios::beg);
		Binary bin(this->m_metadata[a_index].dataSize);
		m_input.read(bin.data(), bin.size());
		return bin;
	}

	[[nodiscard]]  inline Binary read(BinaryFile<Description>::const_iterator iter)
	{
		m_input.seekg(iter->dataOffset, std::ios::beg);
		Binary bin(iter->dataSize);
		m_input.read(bin.data(), bin.size());
		return bin;
	}


};