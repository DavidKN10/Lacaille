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
        deleteFromStorage(filepath, fileType);

        return crow::response(200, "File deleted successfully.");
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