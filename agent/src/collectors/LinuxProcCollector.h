
#pragma once

#include "collectors/ICollector.h"

namespace monitor {
class LinuxProcCollector : public ICollector{

public:
    LinuxProcCollector() = default;
    ~LinuxProcCollector() override = default;

    // This method inherits from the ICollector interface.
    MetricSample collect() override;

private:
    // To calculate the CPU percentage, we need the values ​​from the previous moment.
    uint64_t prev_user_   = 0;
    uint64_t prev_nice_   = 0;
    uint64_t prev_system_ = 0;
    uint64_t prev_idle_   = 0;
    uint64_t prev_iowait_ = 0;
    // On the first execution, there is no previous value; therefore, we return 0 for the CPU percentage.
    bool is_first_run_ = true;
};

} // namespace monitor
