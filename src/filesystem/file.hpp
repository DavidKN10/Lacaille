#pragma once

// standard library
#include <filesystem>
#include <fstream>
#include <print>

// Lacaille headers
#include <core/types.hpp>

namespace fs = std::filesystem;

namespace lacaille {
void createStorageDirectory();

void saveToStorage(const std::string& filename, const std::string& file);
}
