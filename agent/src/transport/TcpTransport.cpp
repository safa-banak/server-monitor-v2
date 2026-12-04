#include "transport/TcpTransport.h"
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

    sock_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd_ < 0) {
        std::cerr << "Failed to create socket\n";
        return false;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_);

    if (inet_pton(AF_INET, host_.c_str(), &server_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address: " << host_ << "\n";
        disconnect();
        return false;
    }

    if (::connect(sock_fd_, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection failed to " << host_ << ":" << port_ << "\n";
        disconnect();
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
