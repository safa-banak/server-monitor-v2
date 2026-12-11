#include "core/AgentLoop.h"
#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>
#include <unistd.h>

namespace monitor {

AgentLoop::AgentLoop(std::unique_ptr<ICollector> collector, 
                     std::unique_ptr<ITransport> transport,
                     std::string host_id,
                     std::string hostname,
                     int interval_ms)
    : collector_(std::move(collector)),
      transport_(std::move(transport)),
      host_id_(std::move(host_id)),
      hostname_(std::move(hostname)),
      interval_ms_(interval_ms) {}

void AgentLoop::run() {
    std::cout << "Agent started. Host: " << hostname_ 
              << " (ID: " << host_id_ << ")" << std::endl ;
    std::cout << "Sending metrics every " << interval_ms_ << " ms." << std::endl;

    int backoff_sec = 1;

    while (true) {
        // 1. تلاش برای اتصال
        if (!transport_->connect()) {
            std::cerr << "Retrying in " << backoff_sec << " seconds...\n";
            std::this_thread::sleep_for(std::chrono::seconds(backoff_sec));
            // افزایش تدریجی زمان انتظار تا سقف ۳۰ ثانیه
            backoff_sec = std::min(backoff_sec * 2, 30);
            continue;
        }

        // اگر وصل شد، backoff را ریست کن
        backoff_sec = 1;
        std::cout << "Connected to Collector." << std::endl;

        // 2. حلقه ارسال داده
        while (true) {
            MetricSample sample = collector_->collect();

            // ساخت JSON دستی (NDJSON)
            std::ostringstream json;
            json << "{"
                 << "\"type\":\"metrics\","
                 << "\"v\":1,"
                 << "\"host_id\":\"" << host_id_ << "\","
                 << "\"hostname\":\"" << hostname_ << "\","
                 << "\"ts_ms\":" << sample.ts_ms << ","
                 << "\"seq\":" << ++seq_ << ","
                 << "\"cpu_pct\":" << sample.cpu_pct << ","
                 << "\"mem_total\":" << sample.mem_total << ","
                 << "\"mem_used\":" << sample.mem_used << ","
                 << "\"load1\":" << sample.load1
                 << "}";

            if (!transport_->send_line(json.str())) {
                std::cerr << "Send failed. Disconnecting...\n";
                transport_->disconnect();
                break; // برگشت به حلقه اتصال
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms_));
        }
    }
}

} // namespace monitor
