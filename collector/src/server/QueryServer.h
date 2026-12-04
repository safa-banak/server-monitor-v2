#pragma once
#include <string>
#include <atomic>
#include "storage/SqliteSink.h"

namespace monitor {

class QueryServer {
public:
    QueryServer(int port, SqliteSink& sink);
    ~QueryServer();

    QueryServer(const QueryServer&) = delete;
    QueryServer& operator=(const QueryServer&) = delete;

    void run();
    void stop();

private:
    void handle_client(int client_fd);

    int port_;
    SqliteSink& sink_;
    std::atomic<bool> running_{true};
    int server_fd_ = -1;
};
} // namespace monitor

