#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include "./TCPSocket.h"

class TCPServer{
private:
    TCPSocket socket;
    int family;
    int protocol;

public:
    TCPServer (int family, int protocol):
        socket(family, protocol),
        family(family),
        protocol(protocol)
    {}

    void bind_to(int port) {
        struct sockaddr_in addr;
        addr.sin_family = family;
        addr.sin_port = htons(port);
        addr.sin_addr.s_addr = INADDR_ANY;

        int res;
        if ((res = bind(socket.get_socket(), (struct sockaddr*)&addr, sizeof(addr))) < 0) {
            throw std::runtime_error("Bind Error");
        }
    }

    void start_listening(int queue_lim) {
        int res;
        if ((res = listen(socket.get_socket(), queue_lim)) < 0) {
            throw std::runtime_error("Listen Error");
        }
    }

    TCPSocket accept_sock() {
        sockaddr_storage client_addr{};
        int addrlen = static_cast<int>(sizeof(client_addr));

        SOCKET client_fd = accept(
            socket.get_socket(),
            reinterpret_cast<sockaddr*>(&client_addr),
            &addrlen
        );
        if (client_fd == INVALID_SOCKET) {
            throw std::runtime_error("Accept Error");
        }

        return TCPSocket(client_fd);
    }
};


#endif