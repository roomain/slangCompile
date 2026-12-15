#pragma once
#pragma once
/***********************************************
* @headerfile crc_compute.h
* @date 16 / 11 / 2026
* @author Roomain
************************************************/
#include <vector>
#include <string>
#include <unordered_map>
#include <filesystem>

struct FileInfo
{
	std::filesystem::path filePath;
	uint32_t crc;
};

using FileCRCMap = std::unordered_map<std::string, FileInfo>;


[[nodiscard]] uint32_t computeCRC(const std::string& a_filename);
[[nodiscard]] FileCRCMap getCRCs(const std::string& a_directory, const std::vector<std::string>& a_extensions);