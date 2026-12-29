#include <filesystem/file.hpp>

namespace lacaille {
void createStorageDirectory() {
    if (fs::create_directory("storage")) {
        std::println("Directory storage created.");
    } else {
        std::println("Directory storeage already exists or could not be created."); 
    }
}

void saveToStorage(const std::string& filename, const std::string& file) {
    std::ofstream out("storage/" + filename, std::ios::binary);
    out.write(file.data(), file.size());
    out.close();
}
} // namespace lacaille
