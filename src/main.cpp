// standard library 
#include <iostream>
#include <print>

// third party headers

// Lacaille headers
#include <server/server.hpp>

int main() {
    lacaille::Server server("0.0.0.0", 443);
    server.start();

    return 0;
}