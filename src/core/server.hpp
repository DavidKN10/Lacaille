#pragma once

// standard library
#include <mutex>
#include <print>

// third party headers
#include <crow.h>
#include <nlohmann/json.hpp>

// Lacaille headers
#include <core/types.hpp>

using nlohmann::json;

namespace lacaille {
class Server {
private:
    json sendData_{};
    json receiveData_{};
    std::mutex mtx_{};
    std::string address_{};
    i16 port_{};
    crow::SimpleApp app_{};

public:
    Server() {
    }

    Server(std::string addr, i16 port)
        : address_(addr),
          port_(port) {
    }

    void start();
};
} // namespace lacaille
