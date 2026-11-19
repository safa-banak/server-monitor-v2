#include <iostream>
#include <thread>
#include <chrono>
#include "collectors/LinuxProcCollector.h"

int main() {
    monitor::LinuxProcCollector collector;

    std::cout << "--- First Sample (Initializing deltas) ---\n";
    auto s1 = collector.collect();
    std::cout << "CPU: " << s1.cpu_pct << "%\n\n";

    std::cout << "Waiting 1 second...\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::cout << "\n--- Second Sample (Real metrics) ---\n";
    auto s2 = collector.collect();
    std::cout << "CPU:       " << s2.cpu_pct << " %\n";
    std::cout << "RAM Total: " << (s2.mem_total / 1024 / 1024) << " MB\n";
    std::cout << "RAM Used:  " << (s2.mem_used / 1024 / 1024) << " MB\n";
    std::cout << "Load1:     " << s2.load1 << "\n";

    return 0;
}
