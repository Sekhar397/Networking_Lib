#include <string>
#include "./../socket_programming/SocketStartUp.h"
#include <cstdint>

class DNSResolver {
private:
    addrinfo* addr{};
public:
    DNSResolver(const DNSResolver&) = delete;
    DNSResolver& operator=(const DNSResolver&) = delete;

    DNSResolver(
        const std::string& hostname,
        const uint16_t port,
        int family = AF_UNSPEC,
        int socktype = SOCK_STREAM,
        int protocol = IPPROTO_TCP
    ) {
        const std::string service = std::to_string(port);
        
        addr = resolve(
            hostname,
            service,
            family,
            socktype,
            protocol
        );
    }

    DNSResolver(
        const std::string& hostname,
        const std::string& port,
        int family = AF_UNSPEC,
        int socktype = SOCK_STREAM,
        int protocol = IPPROTO_TCP
    ) {
        addr = resolve(hostname, port, family, socktype, protocol);
    }

    addrinfo* get() {
        return addr;
    }

    static addrinfo* resolve(
        const std::string& hostname,
        const std::string& port,
        int family = AF_UNSPEC,
        int socktype = SOCK_STREAM,
        int protocol = IPPROTO_TCP
    ) {
        WinSockInit::get_instance();

        addrinfo hints{};
        hints.ai_family = family;
        hints.ai_socktype = socktype;
        hints.ai_protocol = protocol;

        addrinfo* result = nullptr;

        int status = getaddrinfo(
            hostname.c_str(),
            port.c_str(),
            &hints,
            &result
        );

        if (status != 0) {
            throw std::runtime_error("Domain Name Resolution Error");
        }
        return result;
    }

    ~DNSResolver() {
        freeaddrinfo(addr);
    }
};