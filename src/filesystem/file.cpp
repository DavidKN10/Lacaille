#include <filesystem/file.hpp>

namespace lacaille {
i32 createStorageDirectory() {
    if (fs::create_directory("storage")) {
        std::println("Directory storage created.");
        return std::to_underlying(ServerResult::SUCCESS);
    } else {
        std::println("Directory storeage already exists or could not be created.");
        return std::to_underlying(ServerResult::ERR_STORAGE_DIR);
    }
}

void saveToStorage(const std::string& filename, const std::string& file) {
    std::ofstream out("storage/" + filename, std::ios::binary);
    out.write(file.data(), file.size());
    out.close();
}

i32 deleteFromStorage(const std::string& path, const std::string& fileType) {
    try {
        if (fileType == "folder") {
            if (std::filesystem::remove_all(path)) {
                std::println("Folder deleted successfully.");
                return std::to_underlying(ServerResult::SUCCESS);
            } else {
                std::println("Folder did not exist.");
                return std::to_underlying(ServerResult::ERR_DELETE_FOLDER);
            }
        } else {
            if (std::filesystem::remove(path)) {
                std::println("File deleted successfully.");
                return std::to_underlying(ServerResult::SUCCESS);
            } else {
                std::println("File did not exist.");
                return std::to_underlying(ServerResult::ERR_DELETE_FILE);
            }
        }
    } catch (const std::filesystem::filesystem_error& err) {
        std::println("Error: {}", err.what());
        return std::to_underlying(ServerResult::ERR_FILESYSTEM);
    }
}

std::vector<File> getDirectory(const std::string& path) {
    fs::path dirPath = path;
    std::vector<File> files{};
    try {
        if (fs::exists(dirPath) && fs::is_directory(dirPath)) {
            for (const auto& entry : fs::directory_iterator(dirPath)) {
                File currentFile{};
                currentFile.name = entry.path().filename().string();
                currentFile.path = entry.path().string();

                auto& entryPath = entry.path();
                if (entry.is_regular_file()) {
                    currentFile.type = entryPath.extension().string().substr(1);
                    currentFile.size = entry.file_size();
                } else if (entry.is_directory()) {
                    currentFile.type = "folder";
                } else {
                    currentFile.type = "other";
                }

                auto ftime = entry.last_write_time();
                // convert to local time zone
                auto sysTime = std::chrono::clock_cast<std::chrono::system_clock>(ftime);
                auto localTime = std::chrono::zoned_time(std::chrono::current_zone(), sysTime);
                auto localTimeFloor = floor<std::chrono::seconds>(localTime.get_local_time()); // remove fractional nanoseconds
                currentFile.date = std::format("{:%Y-%m-%d %H:%M:%S}", localTimeFloor);
                files.push_back(currentFile);
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::println("Filesystem error: {}", e.what());
    }
    return files;
}

std::string getFilesAsJson(std::vector<File>& directory) {
    json jsonFiles = directory;
    return jsonFiles.dump();
}
} // namespace lacaille
