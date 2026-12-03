#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include "TCPSocket.h"
#include "./../Utility/utility.h"

class TCPClient{
private:
    TCPSocket socket;
    int family;
    int protocol;
public:
    TCPClient(int family=AF_UNSPEC, int protocol=IPPROTO_TCP) :
        socket(family, protocol),
        family(family),
        protocol(protocol)
    {}

    void connect_to(std::string& IP_Domain, int port, bool IP) {
        int res = 0;
        if (IP) {
            int addr_len = 0;
            struct sockaddr_storage storage{};
            
            if (family == AF_INET) {
                struct sockaddr_in addr{};
                addr.sin_family = AF_INET;
                addr.sin_port = htons(port);
                inet_pton(AF_INET, IP_Domain.c_str(), &addr.sin_addr);

                memcpy(&storage, &addr, sizeof(addr));
                addr_len = sizeof(sockaddr_in);
            }
            else {
                struct sockaddr_in6 addr{};
                addr.sin6_family = AF_INET6;
                addr.sin6_port=htons(port);
                inet_pton(AF_INET6, IP_Domain.c_str(), &addr.sin6_addr);

                memcpy(&storage, &addr, sizeof(addr));
                addr_len = sizeof(sockaddr_in6);
            }

            res = connect(socket.get_socket(), (const sockaddr*)&storage, addr_len);
        }
        else {
            DNSResolver resolver(IP_Domain, port, family, SOCK_STREAM, protocol);
            addrinfo* IP_list = resolver.get();
            
            res = connect(socket.get_socket(), (const sockaddr*)IP_list->ai_addr, IP_list->ai_addrlen);
        }

        if (res < 0) {
            throw std::runtime_error("Connection Error");
        }
    }

    TCPSocket& get_socket() {
        return socket;
    }
};

#endif