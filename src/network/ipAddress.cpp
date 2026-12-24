#include <network/ipAddress.hpp>

std::string getLocalIp() {
#ifdef _WIN32
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return "0.0.0.0";
    }
#endif

    SocketHandle sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == INVALID_SOCK) {
#ifdef _WIN32
        WSACleanup();
#endif
        return "0.0.0.0";
    }

    sockaddr_in remoteAddress{};
    remoteAddress.sin_family = AF_INET;
    remoteAddress.sin_port = htons(53); // DNS port
    inet_pton(AF_INET, "8.8.8.8", &remoteAddress.sin_addr);

    std::string localIp = "0.0.0.0";

    // connect() on a UDP socket sends no packets, it just queries the OS routing table
    if (connect(sock, reinterpret_cast<sockaddr*>(&remoteAddress), sizeof(remoteAddress)) == 0) {
        sockaddr_in localAddress{};
        socklen_t addressLength = sizeof(localAddress);
        if (getsockname(sock, reinterpret_cast<sockaddr*>(&localAddress), &addressLength) == 0) {
            char buffer[INET_ADDRSTRLEN];
            if (inet_ntop(AF_INET, &localAddress.sin_addr, buffer, sizeof(buffer))) {
                localIp = buffer;
            }
        }
    }

    closeSocket(sock);

#ifdef _WIN32
    WSACleanup();
#endif

    return localIp;
}