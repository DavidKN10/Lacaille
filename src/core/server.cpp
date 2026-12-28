#include <core/server.hpp>

namespace lacaille {
void Server::start() {
    crow::mustache::set_global_base("web");

    CROW_ROUTE(app_, "/")([]() { 
        auto page = crow::mustache::load_text("index.html");
        return page;
    });

    app_.bindaddr(address_).port(port_).multithreaded().run();
}
} // namespace lacaille