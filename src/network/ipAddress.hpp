#pragma once

// standard library
#include <iostream>
#include <print>
#include <string>

#ifdef _WIN32
#include <WS2tcpip.h>
#include <WinSock2.h>
#pragma comment(lib, "ws2_32.lib")

using SocketHandle = SOCKET;
constexpr SocketHandle INVALID_SOCK = INVALID_SOCKET;
inline void closeSocket(SocketHandle s) {
    closesocket(s);
}
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using SocketHandle = int;
constexpr SocketHandle INVALID_SOCK = -1;
inline void closeSocket(SocketHandle s) {
    close(s);
}
#endif

std::string getLocalIp();
