#include "server/QueryServer.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace monitor {

QueryServer::QueryServer(int port, SqliteSink& sink)
    : port_(port), sink_(sink) {}

QueryServer::~QueryServer() {
    stop();
    if (server_fd_ != -1) {
        close(server_fd_);
    }
}

void QueryServer::stop() {
    running_ = false;
    if (server_fd_ != -1) {
	shutdown(server_fd_, SHUT_RDWR);
        close(server_fd_);
        server_fd_ = -1;
    }
}

void QueryServer::run() {
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ == -1) {
        std::cerr << "[QueryServer] Socket creation failed.\n";
        return;
    }

    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(server_fd_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "[QueryServer] Bind failed on port " << port_ << "\n";
        close(server_fd_);
        server_fd_ = -1;
        return;
    }

    if (listen(server_fd_, 10) < 0) {
        std::cerr << "[QueryServer] Listen failed.\n";
        close(server_fd_);
        server_fd_ = -1;
        return;
    }

    std::cout << "[QueryServer] Listening on port " << port_ << "..." << std::endl;

    while (running_) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd_, (struct sockaddr*)&client_addr, &client_len);
        
        if (client_fd < 0) {
            if (running_) std::cerr << "[QueryServer] Accept failed.\n";
            continue;
        }

        std::thread(&QueryServer::handle_client, this, client_fd).detach();
    }
}

void QueryServer::handle_client(int client_fd) {
    char buffer[4096];
    std::string accumulated_buffer;

    // حلقه خواندن درخواست از داشبورد
    while (running_) {
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) break; // داشبورد قطع شد

        buffer[bytes_read] = '\0';
        accumulated_buffer.append(buffer, bytes_read);

        size_t pos;
        while ((pos = accumulated_buffer.find('\n')) != std::string::npos) {
            std::string line = accumulated_buffer.substr(0, pos);
            accumulated_buffer.erase(0, pos + 1);

            if (line.empty()) continue;

            try {
                json req = json::parse(line);
                
                // بررسی نوع پیام (اگر query بود)
                if (req["type"] == "query") {
                    std::string host_id = req["host_id"].get<std::string>();
                    int limit = req["limit"].get<int>();

                    // گرفتن دیتا از دیتابیس (که در فایل قبلی ساختیم)
                    std::string response = sink_.query_last(host_id, limit);

                    // ارسال جواب به داشبورد
                    if (send(client_fd, response.c_str(), response.size(), 0) < 0) {
                        std::cerr << "[QueryServer] Send failed.\n";
                    }
                }
            } catch (const std::exception& e) {
                std::cerr << "[QueryServer] JSON Parse error: " << e.what() << "\n";
            }
        }
    }

    close(client_fd);
    std::cout << "[QueryServer] Client disconnected." << std::endl;
}

} // namespace monitor
