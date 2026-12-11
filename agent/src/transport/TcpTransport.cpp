#include "transport/TcpTransport.h"
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

namespace monitor {

TcpTransport::TcpTransport(std::string host, uint16_t port)
    : host_(std::move(host)), port_(port) {}

TcpTransport::~TcpTransport() {
    disconnect();
}

bool TcpTransport::connect() {
    disconnect(); // اگر از قبل باز است، ببند

 struct addrinfo hints, *res, *p;
    int status;
    char port_str[6];
    snprintf(port_str, sizeof(port_str), "%d", port_);

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET; // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP

    // تابع getaddrinfo هم IP و هم Hostname رو پشتیبانی می‌کنه
    if ((status = getaddrinfo(host_.c_str(), port_str, &hints, &res)) != 0) {
        std::cerr << "getaddrinfo error: " << gai_strerror(status) << "\n";
        return false;
    }

    for (p = res; p != nullptr; p = p->ai_next) {
        sock_fd_ = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock_fd_ == -1) continue;

        if (::connect(sock_fd_, p->ai_addr, p->ai_addrlen) != -1) {
            break; // اتصال موفقیت‌آمیز بود
        }
        close(sock_fd_);
        sock_fd_ = -1;
    }

    freeaddrinfo(res);

    if (sock_fd_ == -1) {
        std::cerr << "Invalid address or connection failed: " << host_ << "\n";
        return false;
    }

    return true;
}

bool TcpTransport::send_line(const std::string& line) {
    if (sock_fd_ < 0) return false;

    std::string msg = line + "\n";
    ssize_t sent = ::send(sock_fd_, msg.c_str(), msg.length(), 0);
    
    if (sent < 0) {
        std::cerr << "Failed to send data\n";
        return false;
    }
    return true;
}

void TcpTransport::disconnect() {
    if (sock_fd_ >= 0) {
        ::close(sock_fd_);
        sock_fd_ = -1;
    }
}

} // namespace monitor
