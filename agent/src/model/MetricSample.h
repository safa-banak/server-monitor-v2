#pragma once

#include <cstdint>

namespace monitor {

struct MetricSample {
	int64_t  ts_ms;              //  (Unix timestamp in ms)
	double   cpu_pct;	     //  CPU percentage (0.0 to 100.0)
	uint64_t mem_total;	     //  Total RAM (bytes)
	uint64_t mem_used;	     //  Used RAM  (bytes)
	double   load1;		     //  Average system load over the last 1 minute

};

}  // namespace monitor
