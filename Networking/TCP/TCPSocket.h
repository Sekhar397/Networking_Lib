#ifndef TCPSOCKET_H
#define TCPSOCKET_H

#include "./../socket_programming/Socket.h"

class TCPSocket : public Socket {
public:
    TCPSocket (int family, int protocol) : 
        Socket(family, SOCK_STREAM, protocol)
    {}

    TCPSocket(TCPSocket&&) noexcept = default;
    TCPSocket& operator=(TCPSocket&&) noexcept = default;

    explicit TCPSocket(SOCKET existing_fd) : Socket(existing_fd) {}

    void sendMessage(const std::string& message) override {
        if (message.size() > MAX_MSG_LEN)
            throw std::runtime_error("Data limit exceeded");

        send_msg_len(message.size());

        int total_sent = 0;
        while (total_sent < message.size()) {
            int sent = send(socket_fd, message.data() + total_sent, message.size() - total_sent, 0);

            if (sent == 0)
                throw std::runtime_error("Socket Closed");
            if (sent < 0)
                throw std::runtime_error("Socket Error");

            total_sent += sent;
        }
    }

    std::string recvMessage() override {
        std::string msg;

        uint32_t msg_len = read_msg_len();
        if (msg_len > MAX_MSG_LEN)
            throw std::runtime_error("Data limit exceeded");
        
        uint32_t total_recvd = 0;
        while (total_recvd < msg_len) {
            uint32_t recv_remaining = msg_len - total_recvd;
            uint32_t to_recv = (recv_remaining > SOCKET_BUFFER_SIZE) ? SOCKET_BUFFER_SIZE : recv_remaining;
            uint32_t recvd = recv(socket_fd, recv_buffer, to_recv, 0);
            
            if (recvd == 0)
                throw std::runtime_error("Socket Closed");

            if (recvd < 0)
                throw std::runtime_error("Socket Error");
            
            msg.append(recv_buffer, recvd);
            total_recvd += recvd;
        }
        return msg;
    }
};

#endif