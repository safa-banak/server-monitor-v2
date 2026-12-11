#include "server/TcpIngestServer.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <chrono>
#include <thread>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace monitor {

TcpIngestServer::TcpIngestServer(int port, SqliteSink& sink)
    : port_(port), sink_(sink) {}

TcpIngestServer::~TcpIngestServer() {
    stop();
    if (server_fd_ != -1) {
        close(server_fd_);
    }
}

void TcpIngestServer::stop() {
    running_ = false;
    if (server_fd_ != -1) {
        shutdown(server_fd_, SHUT_RDWR);
        close(server_fd_);
        server_fd_ = -1;
    }
}

void TcpIngestServer::run() {
    // 1. ساخت سوکت (IPv4, Stream, TCP)
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ == -1) {
        std::cerr << "[IngestServer] Socket creation failed.\n";
        return;
    }

    // 2. تنظیم SO_REUSEADDR
    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 3. آماده‌سازی آدرس و پورت
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    // 4. Bind
    if (bind(server_fd_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "[IngestServer] Bind failed on port " << port_ << "\n";
        close(server_fd_);
        server_fd_ = -1;
        return;
    }

    // 5. Listen
    if (listen(server_fd_, 10) < 0) {
        std::cerr << "[IngestServer] Listen failed.\n";
        close(server_fd_);
        server_fd_ = -1;
        return;
    }

    std::cout << "[IngestServer] Listening on port " << port_ << "..." << std::endl;

    // 6. حلقه Accept
    while (running_) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd_, (struct sockaddr*)&client_addr, &client_len);
        
        if (client_fd < 0) {
            if (running_) {
                std::cerr << "[IngestServer] Accept failed.\n";
            }
            continue;
        }

        // 7. ساخت Thread برای هر کلاینت
        std::thread(&TcpIngestServer::handle_client, this, client_fd).detach();
    }
}

void TcpIngestServer::handle_client(int client_fd) {
    char buffer[4096];
    std::string accumulated_buffer;

    while (running_) {
        // 1. خواندن از سوکت
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            break; // کلاینت قطع شد یا خطا رخ داد
        }

        // 2. اضافه کردن به بافر تجمعی
        buffer[bytes_read] = '\0';
        accumulated_buffer.append(buffer, bytes_read);

        // 3. پردازش خط به خط (NDJSON)
        size_t pos;
        while ((pos = accumulated_buffer.find('\n')) != std::string::npos) {
            std::string line = accumulated_buffer.substr(0, pos);
            accumulated_buffer.erase(0, pos + 1);

            if (line.empty()) continue;

            try {
                json j = json::parse(line);
                
                long long received_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count();

                sink_.insert_sample(
                    j["host_id"].get<std::string>(),
                    j["hostname"].get<std::string>(),
                    j["ts_ms"].get<long long>(),
                    received_at_ms,
                    j["cpu_pct"].get<double>(),
                    j["mem_total"].get<long long>(),
                    j["mem_used"].get<long long>(),
                    j["load1"].get<double>()
                );
            } catch (const std::exception& e) {
                std::cerr << "[IngestServer] JSON Parse error: " << e.what() 
                          << " | Line: " << line << "\n";
            }
        }
    }

    close(client_fd);
    std::cout << "[IngestServer] Client disconnected.\n";
}

} // namespace monitor
