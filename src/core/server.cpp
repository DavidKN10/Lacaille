#include <core/server.hpp>

namespace lacaille {
void Server::start() {
    crow::mustache::set_global_base("web");

    CROW_ROUTE(app_, "/")([]() {
        auto page = crow::mustache::load_text("index.html");
        return page;
    });

    CROW_ROUTE(app_, "/upload").methods("POST"_method)([](const crow::request& req) {
        auto file = req.body;
        std::string filename = req.url_params.get("filename");
        if (filename.empty()) {
            return crow::response(400, "Filename is required.");
        }

        lacaille::saveToStorage(filename, file);

        return crow::response(200, "File uploaded successfully.");
    });

    CROW_ROUTE(app_, "/delete").methods("DELETE"_method)([](const crow::request& req) {
        auto fileName = req.url_params.get("filename");
        auto fileType = req.url_params.get("type");

        if (!fileName || !fileType) {
            return crow::response(400, "Filename and type are required.");
        }

        std::string filepath = "storage/" + std::string(fileName);
        i32 result = deleteFromStorage(filepath, fileType);

        if (result == std::to_underlying(ServerResult::SUCCESS)) {
            return crow::response(200, "File deleted successfully.");
        } else if (result == std::to_underlying(ServerResult::ERR_DELETE_FILE)) {
            return crow::response(400, "Failed to delete file.");
        } else if (result == std::to_underlying(ServerResult::ERR_DELETE_FOLDER)) {
            return crow::response(400, "Failed to delete folder.");
        } else if (result == std::to_underlying(ServerResult::ERR_FILESYSTEM)) {
            return crow::response(400, "Failed to delete due to filesystem error.");
        }
    });

    CROW_ROUTE(app_, "/files")([]() {
        auto files = lacaille::getDirectory("storage");
        auto jsonResponse = lacaille::getFilesAsJson(files);

        crow::response res(200, jsonResponse);
        return res;
    });

    app_.bindaddr(address_).port(port_).multithreaded().run();
}
} // namespace lacaille