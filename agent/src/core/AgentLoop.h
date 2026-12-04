#include "collectors/ICollector.h"
#include "transport/ITransport.h"
#include <memory>
#include <string>

namespace monitor {

class AgentLoop {
public:
    // Dependency Injection: AgentLoop does not know where the data comes from or where it goes! 
    AgentLoop(std::unique_ptr<ICollector> collector,
	      std::unique_ptr<ITransport> transport,
	      std::string host_id,
	      std::string hostname,
	      int interval_ms);

    ~AgentLoop() = default;

    // Start the main program loop 
    void run();

private:
    std::unique_ptr<ICollector> collector_;
    std::unique_ptr<ITransport> transport_;
    std::string host_id_;
    std::string hostname_;
    int interval_ms_;
    uint64_t seq_ = 0;
};

} // namespace monitor
