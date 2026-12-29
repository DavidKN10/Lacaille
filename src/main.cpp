// standard library
#include <iostream>
#include <print>

// third party headers

// Lacaille headers
#include <core/server.hpp>
#include <network/ipAddress.hpp>

int main() {
    lacaille::createStorageDirectory(); 

    std::string ip = getLocalIp();
    std::println("Detected LAN IP: {}", ip);
    lacaille::Server server(ip, 3000);
    server.start();

    

    return 0;
}