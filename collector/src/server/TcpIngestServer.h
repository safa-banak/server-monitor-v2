#pragma once
#include <string>
#include <atomic>
#include "storage/SqliteSink.h"

namespace monitor {

class TcpIngestServer {
public:
    TcpIngestServer(int port, SqliteSink& sink);
    ~TcpIngestServer();

    // Preventing Copying (Rule of Five)
    TcpIngestServer(const TcpIngestServer&) = delete;
    TcpIngestServer& operator=(const TcpIngestServer&) = delete;

    void run();   // Blocking loop for listening on a port
    void stop();  // Method for a clean server shutdown

private:
    void handle_client(int client_fd); //Function for managing each connected client
    int port_;
    SqliteSink& sink_;                  //A reference to the database (since we do not own it)
    std::atomic<bool> running_{true};
    int server_fd_ = -1;
};

} // namespace monitor
