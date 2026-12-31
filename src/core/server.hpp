#pragma once

// standard library
#include <mutex>
#include <print>
#include <utility>

#define CROW_STATIC_DIRECTORY "web/"
#define CROW_STATIC_ENDPOINT "/static/<path>"

// third party headers
#include <crow.h>
#include <nlohmann/json.hpp>

// Lacaille headers
#include <core/types.hpp>
#include <filesystem/file.hpp>

using nlohmann::json;

namespace lacaille {
class Server {
private:
    std::mutex mtx_{};
    std::string address_{};
    i16 port_{};
    crow::SimpleApp app_{};

public:
    Server(std::string addr, i16 port)
        : address_(addr),
          port_(port) {
    }

    void start();
};
} // namespace lacaille
