#include "crc_compute.h"
#include <fstream>
#include <filesystem>
#include <crc32c/crc32c.h>

uint32_t computeCRC(const std::string& a_filename)
{
    std::ifstream file(a_filename, std::ios_base::ate);
    size_t fileSize = file.tellg();
    file.seekg(0);
    std::vector<char> bin(fileSize);
    file.read(bin.data(), fileSize);
    return crc32c::Crc32c(bin.data(), fileSize);
}

FileCRCMap getCRCs(const std::string& a_directory, const std::vector<std::string>& a_extensions)
{
    FileCRCMap crcMap;
    std::filesystem::path resourceDirectory(a_directory);
    for (auto const& entry : std::filesystem::recursive_directory_iterator{ resourceDirectory })
    {
        if (entry.is_regular_file() && std::ranges::find(a_extensions, entry.path().extension()) != a_extensions.cend())
        {
            crcMap.try_emplace(entry.path().filename().string(),
                FileInfo{ entry.path(), computeCRC(entry.path().string()) });
        }
    }
    return crcMap;
}