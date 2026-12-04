#include "core/AgentLoop.h"
#include "collectors/LinuxProcCollector.h"
#include "transport/TcpTransport.h"
#include <iostream>
#include <fstream>
#include <unistd.h>

std::string get_hostname() {
    char buf[256];
    if (gethostname(buf, sizeof(buf)) == 0) {
        return std::string(buf);
    }
    return "unknown-host";
}

std::string get_host_id() {
    std::ifstream f("/etc/machine-id");
    std::string id;
    if (f >> id) return id;
    return "unknown-id";
}

int main() {
    // 1. ساخت قطعات (Dependency Injection)
    auto collector = std::make_unique<monitor::LinuxProcCollector>();
    auto transport = std::make_unique<monitor::TcpTransport>("127.0.0.1", 9000);

    std::string host_id = get_host_id();
    std::string hostname = get_hostname();
    int interval_ms = 2000;

    // 2. ساخت و اجرای AgentLoop
    monitor::AgentLoop loop(
        std::move(collector), 
        std::move(transport), 
        host_id, 
        hostname, 
        interval_ms
    );

    loop.run(); // این متد هرگز برنمی‌گردد (Infinite Loop)

    return 0;
}
