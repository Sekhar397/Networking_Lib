#ifndef SOCKET_H
#define SOCKET_H

#include "SocketStartUp.h"
// #include <array>
#include <cstdint>
#include <string>

#define SOCKET_BUFFER_SIZE 4096
#define MSG_BYTE_SIZE 4
#define MAX_MSG_LEN (10 * 1024 * 1024)

class Socket{
protected:
    SOCKET socket_fd = INVALID_SOCKET;

    explicit Socket(SOCKET existing_fd) : socket_fd(existing_fd) {
        WinSockInit::get_instance();
    }

    char recv_buffer[SOCKET_BUFFER_SIZE]{};
    // std::array<char, SOCKET_BUFFER_SIZE> send_buffer{};

    uint32_t read_msg_len() { 
        char msg_len[MSG_BYTE_SIZE]{};

        int total_recvd = 0;
        while (total_recvd < MSG_BYTE_SIZE) {
            int recvd = recv(socket_fd, msg_len + total_recvd, MSG_BYTE_SIZE - total_recvd, 0);

            if (recvd == 0)
                throw std::runtime_error("Connection Closed");
            if (recvd < 0)
                throw std::runtime_error("Socket Error");

            total_recvd += recvd;
        }

        uint32_t msg_len_int = 0;
        memcpy(&msg_len_int, msg_len, MSG_BYTE_SIZE);

        return ntohl(msg_len_int);
    }

    void send_msg_len(uint32_t msg_len) {
        msg_len = htonl(msg_len);

        int total_sent = 0;
        while (total_sent < MSG_BYTE_SIZE) {
            int sent = send(socket_fd, (char*)(&msg_len) + total_sent, MSG_BYTE_SIZE - total_sent, 0);

            if (sent == 0)
                throw std::runtime_error("Connection Closed");
            if (sent < 0)
                throw std::runtime_error("Socket Error");
            
                total_sent += sent;
        }
    }

public:

    SOCKET get_socket() {
        return socket_fd;
    }

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket (Socket&& other) noexcept :
        socket_fd(other.socket_fd)
    {
        other.socket_fd = INVALID_SOCKET;
    }

    Socket& operator=(Socket&& other) noexcept {
        if (this != &other) {
            if (socket_fd != INVALID_SOCKET) {
                closesocket(socket_fd);
            }
            socket_fd = other.socket_fd;
            other.socket_fd = INVALID_SOCKET;
        }
        return *this;
    }

    Socket(int family, int type, int protocol) {
        WinSockInit::get_instance();

        if ((socket_fd = socket(family, type, protocol)) == INVALID_SOCKET) {
            throw std::runtime_error("Socket Failure");
        }
    }

    virtual void sendMessage(const std::string&) = 0;
    virtual std::string recvMessage() = 0;

    virtual ~Socket() {
        if (socket_fd != INVALID_SOCKET)
            closesocket(socket_fd);
    }

    void sendRaw(const std::string& msg) {
        int total_sent = 0;
        while (total_sent < msg.size()) {
            int sent = send(socket_fd, msg.data() + total_sent, msg.size() - total_sent, 0);

            if (sent == 0) {
                break;
            }

            if (sent < 0) {
                throw std::runtime_error("Socket Error\n");
            }

            total_sent += sent;
        }
    }

    std::string recvRaw() {
        std::string data;

        while (true) {
            int recvd = recv(socket_fd, recv_buffer, SOCKET_BUFFER_SIZE, 0);

            if (recvd == 0)
                break;

            if (recvd < 0)
                throw std::runtime_error("Socket Error\n");
            
            data.append(recv_buffer, recvd);
        }

        return data;
    }
};

#endif