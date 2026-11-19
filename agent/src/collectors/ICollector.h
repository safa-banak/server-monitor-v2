#pragma once

#include "model/MetricSample.h"

namespace monitor {

class ICollector {
public:
   virtual ~ICollector() = default;
   
   // Pure virtual method: forces every derived class to implement this
   virtual MetricSample collect() = 0;
};

} // namespace monitor
