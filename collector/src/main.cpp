#include "storage/SqliteSink.h"
#include "server/TcpIngestServer.h"
#include "server/QueryServer.h"
#include <iostream>
#include <csignal>
#include <unistd.h>
#include <thread>

//a global pointer to access from within the signal handler function
//(Since a signal handler can only call simple C functions)
monitor::TcpIngestServer* g_ingest_server = nullptr;
monitor::QueryServer* g_query_server = nullptr;

void signal_handler(int signum) {
    // signum = 2 (SIGINT). but we don't use it!
    const char msg[] = "\n[Collector] Caught SIGINT. stopping...\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);

    if (g_ingest_server)   g_ingest_server->stop();  // running_=false + close(server_fd)
    if (g_query_server)    g_query_server->stop();
}

int main() {
    std::cout << "[Collector] Starting..." << std::endl;

    // 1.Setting up a database on the stack (RAII)
    monitor::SqliteSink sink("monitor.db");

    // 2.Setting up a server on the stack
    monitor::TcpIngestServer ingest_server(9000, sink);
    monitor::QueryServer query_server(9001, sink);
    
    // 3.Saving the server address
    g_ingest_server = &ingest_server;  
    g_query_server = &query_server;

    // 4.Handling Ctrl+C
    std::signal(SIGINT, signal_handler);

    // 5.Running IngestServer in a separate thread (since it is blocking)
    std::thread ingest_thread(&monitor::TcpIngestServer::run, &ingest_server);

    // 6.Running QueryServer in the main thread
    // This line blocks execution until Ctrl+C is pressed
    query_server.run();

    // After exiting QueryServer.run() (i.e. pressing Ctrl+C)
    //  we need to wait for IngestServer to finish.
    if (ingest_thread.joinable()) {
        ingest_thread.join();
    }

    std::cout << "[Collector] Shutdown complete."<< std::endl;
    return 0;
}

