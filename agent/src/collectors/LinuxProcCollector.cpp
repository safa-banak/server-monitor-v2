#include "collectors/LinuxProcCollector.h"
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>

namespace monitor {

MetricSample LinuxProcCollector::collect() {
    MetricSample sample{};

    // 1. زمان فعلی (Unix timestamp in ms)
    auto now = std::chrono::system_clock::now();
    sample.ts_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()).count();

    // 2. خواندن CPU از /proc/stat
    std::ifstream stat_file("/proc/stat");
    std::string line;
    if (std::getline(stat_file, line)) {
        std::istringstream iss(line);
        std::string cpu_label;
        uint64_t user, nice, system, idle, iowait;
        // فرمت: cpu user nice system idle iowait ...
        iss >> cpu_label >> user >> nice >> system >> idle >> iowait;

        if (!is_first_run_) {
            uint64_t total_delta = (user - prev_user_) + 
                                   (nice - prev_nice_) + 
                                   (system - prev_system_) + 
                                   (idle - prev_idle_) + 
                                   (iowait - prev_iowait_);
            
            uint64_t idle_delta = (idle - prev_idle_) + (iowait - prev_iowait_);

            if (total_delta > 0) {
                // فرمول: 100 * (کل زمان - زمان بیکاری) / کل زمان
                sample.cpu_pct = 100.0 * (double)(total_delta - idle_delta) / (double)total_delta;
            }
        }

        // ذخیره مقادیر برای بار بعدی
        prev_user_ = user;
        prev_nice_ = nice;
        prev_system_ = system;
        prev_idle_ = idle;
        prev_iowait_ = iowait;
        is_first_run_ = false;
    }

    // 3. خواندن RAM از /proc/meminfo
    std::ifstream mem_file("/proc/meminfo");
    uint64_t mem_total_kb = 0, mem_avail_kb = 0;
    std::string key;
    uint64_t value;
    std::string unit;

    while (mem_file >> key >> value >> unit) {
        if (key == "MemTotal:") {
            mem_total_kb = value;
        } else if (key == "MemAvailable:") {
            mem_avail_kb = value;
            break; 
        }
    }
    
    // تبدیل کیلوبایت به بایت
    sample.mem_total = mem_total_kb * 1024;
    sample.mem_used = (mem_total_kb - mem_avail_kb) * 1024;

    // 4. خواندن Load1 از /proc/loadavg
    std::ifstream load_file("/proc/loadavg");
    if (load_file >> sample.load1) {
        // فقط مقدار اول (load1) را خواندیم
    }

    return sample;
}

} // namespace monitor
