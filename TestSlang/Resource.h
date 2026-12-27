#pragma once
/***********************************************
* @headerfile Resource.h
* @date 21 / 11 / 2026
* @author Roomain
************************************************/
#include <unordered_map>
#include <filesystem>
#include <string>
#include <vector>
#include <functional>
#include "BinaryFile.h"
#include "crc_compute.h"
#include "Compiler.h"


class IResourcesLogging
{
public:
    virtual void logCompileError(const std::string& a_message) = 0;                     /*!< compilation error log*/
    virtual void range(const unsigned int a_range, const unsigned int a_current) = 0;   /*!< range logging*/
};

template<typename Description> requires std::is_base_of_v<DataDescription, Description>
class Resource
{
private:
    uint32_t a_version;
    BinaryCodec<Description> m_codec;
    std::unique_ptr<IBinaryFile<Description>> m_inputFile;
    std::unordered_map<std::string, std::unique_ptr<Compiler<Description>>> m_compilers; /*!< compiler per extension*/

    std::vector<std::string> availableExtensions()const
    {
        std::vector<std::string> extensions;
        for (const auto& [key, comp] : m_compilers)
            extensions.emplace_back(key);
        return extensions;
    }

    void updateInternal(IResourcesLogging& a_logger, const std::vector<FileDiff>& a_diff, const bool a_removeMissed)
    {
        const auto fileCount = static_cast<unsigned int>(a_diff.size());
        const std::string filename = m_inputFile->filename();
        const std::string temp = m_inputFile->filename() + "_temp";
        // accolade are mandatory
        {
            unsigned int treatedFileCount = 0;
            OBinaryFile<Description> outputFile(temp, a_version, m_codec.encode);
            for (const auto& comparison : a_diff)
            {
                switch (comparison.type)
                {
                case DiffType::diff_equal:
                    outputFile.write(m_inputFile->read(comparison.index), (*m_inputFile.get())[comparison.index]);
                    break;

                case DiffType::diff_removed:
                    if (!a_removeMissed)
                        outputFile.write(m_inputFile->read(comparison.index), (*m_inputFile.get())[comparison.index]);
                    break;

                case DiffType::diff_new:
                case DiffType::diff_updated:
                    writeInternal(a_logger, outputFile, comparison.filePath, comparison.crc);
                    break;
                default:
                    break;
                }
                ++treatedFileCount;
                a_logger.range(fileCount, treatedFileCount);
            }
        }
        m_inputFile.reset();

        std::filesystem::path filenamed(filename);
        std::filesystem::path toRenamed(temp);
        std::filesystem::remove(filenamed);
        std::filesystem::rename(toRenamed, filenamed);
        m_inputFile = std::make_unique<IBinaryFile<Description>>(filename, m_codec.decode);
    }

    void writeInternal(IResourcesLogging& a_logger, OBinaryFile<Description>& a_output, const std::filesystem::path& a_filePath, const uint32_t crc)const
    {
        if (auto iter = m_compilers.find(a_filePath.extension().string()); iter != m_compilers.cend())
        {
            auto error = iter->second->compile(a_filePath.string());
            if (error.errorType == CompilerError::Type::NoError)
            {
                for (const auto& [desc, bin] : *iter->second.get())
                {
                    auto newDesc = desc;
                    newDesc.crc = crc;
                    a_output.write(bin, newDesc);
                }
            }
            else
            {
                // log error
                a_logger.logCompileError(error.errorMessage());
            }
        }
    }

public:
    Resource() = delete;
    explicit Resource(const std::string& a_filename, const uint32_t a_version, const BinaryCodec<Description>& a_codec) : a_version{ a_version }, m_codec{ a_codec },
        m_inputFile{ std::make_unique<IBinaryFile<Description>>(a_filename, m_codec.decode) }
    {}

    template<typename DataCompiler> requires std::is_base_of_v<Compiler<Description>, DataCompiler>
    void addCompiler(std::string_view a_extension)
    {
        m_compilers.emplace(a_extension, std::make_unique<DataCompiler>());
    }

    void update(IResourcesLogging& a_logger, const std::string& a_directory, const bool a_removeMissed = true)
    {
        FileCRCMap crcMap = getCRCs(a_directory, availableExtensions());

        if (m_inputFile && m_inputFile->isOpen())
        {
            // update file
            auto comparisonList = m_inputFile->compare(crcMap);

            // accolade are mandatory
            updateInternal(a_logger, comparisonList, a_removeMissed);

        }
        else if (m_inputFile)
        {
            const auto fileCount = static_cast<unsigned int>(crcMap.size());
            const std::string filename = m_inputFile->filename();
            {
                unsigned int treatedFileCount = 0;
                OBinaryFile<Description> outputFile(m_inputFile->filename(), a_version, m_codec.encode);
                for (const auto& [name, file] : crcMap)
                {
                    writeInternal(a_logger, outputFile, file.filePath, file.crc);

                    ++treatedFileCount;
                    a_logger.range(fileCount, treatedFileCount);
                }
            }
            m_inputFile = std::make_unique<IBinaryFile<Description>>(filename, m_codec.decode);
        }
    }

    [[nodiscard]] constexpr bool isLoaded()const { return m_inputFile.get() != nullptr; }

    using const_iterator = std::vector<Description>::const_iterator;
    constexpr const_iterator cbegin()const { return m_inputFile->cbegin(); }
    constexpr const_iterator cend()const { return m_inputFile->cend(); }
    [[nodiscard]] constexpr size_t countDesc() const noexcept { return m_inputFile->countMetadata(); }
    [[nodiscard]] inline Binary read(const size_t& a_index) { return m_inputFile->read(a_index); }

    [[nodiscard]] bool add(IResourcesLogging& a_logger, const std::vector<std::string>& a_files)
    {
        if (!m_inputFile || m_inputFile->isOpen())
            return false;


        FileCRCMap crcMap = getCRCs(a_files, availableExtensions());
        // update file
        auto comparisonList = m_inputFile->compare(crcMap);
        // accolade are mandatory
        updateInternal(a_logger, comparisonList, false);
        return false;
    }
};