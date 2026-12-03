#ifndef WINSOCK_INIT_H
#define WINSOCK_INIT_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdexcept>


#define LOOPBACK_IP "127.0.0.1"

#pragma comment(lib, "Ws2_32.lib")

class WinSockInit {
private:
    WSADATA wsadata;

    WinSockInit() {
        int result;
        if ((result = WSAStartup(MAKEWORD(2, 2), &wsadata)) != 0) {
            throw std::runtime_error("WSAStartup failed: " + std::to_string(result));
        }
    }
public:
    WinSockInit(const WinSockInit&)=delete;
    WinSockInit& operator=(const WinSockInit&)=delete;

    static WinSockInit& get_instance() {
        static WinSockInit singleton;
        return singleton;
    }

    ~WinSockInit() {
        WSACleanup();
    }
};

#endif