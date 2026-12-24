#include <server/server.hpp>

namespace lacaille {
void Server::start() {
    CROW_ROUTE(app_, "/")([]() { return "hello"; });

    app_.bindaddr(address_).port(port_).multithreaded().run();
}
} // namespace lacaille