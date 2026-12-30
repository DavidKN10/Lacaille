#pragma once

// standard library
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <print>
#include <string>
#include <vector>

// third party headers
#include <nlohmann/json.hpp>

// Lacaille headers
#include <core/types.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace lacaille {
struct File {
    std::string name{};
    std::string type{};
    std::string date{};
    std::string path{};
    u64 size{};
};

inline void to_json(json& j, const File& f) {
    j = json{{"name", f.name}, {"type", f.type}, {"date", f.date}, {"path", f.path}, {"size", f.size}};
}

void createStorageDirectory();

void saveToStorage(const std::string& filename, const std::string& file);

void deleteFromStorage(const std::string& path, const std::string& fileType);

std::vector<File> getDirectory(const std::string& path);

std::string getFilesAsJson(std::vector<File>& directory);
} // namespace lacaille
