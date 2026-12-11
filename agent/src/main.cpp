#include "core/AgentLoop.h"
#include "collectors/LinuxProcCollector.h"
#include "transport/TcpTransport.h"
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <cstdlib>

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

 
    // اگر توی داکر بودیم و فایل نبود، از hostname (که همون ID کانتینر هست) استفاده کن
    char buf[256];
    if (gethostname(buf, sizeof(buf)) == 0) {
        return std::string(buf);
    }

    return "unknown-id";
}

int main() {
    // 1. ساخت قطعات (Dependency Injection)
    auto collector = std::make_unique<monitor::LinuxProcCollector>();

    const char* env_host = std::getenv("COLLECTOR_HOST");
    std::string collector_host = env_host ? env_host : "127.0.0.1";
    auto transport = std::make_unique<monitor::TcpTransport>(collector_host, 9000);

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
