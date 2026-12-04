#pragma once

#include <string>

namespace monitor {

class ITransport {
public:
    virtual ~ITransport() = default;
    
    // Establishing a connection with the server (Collector)
    virtual bool connect() = 0;

    // Sending a data line (NDJSON)
    virtual bool send_line(const std::string& line) = 0;

    //Disconnecting (for reconnecting)
    virtual void disconnect() = 0;
};

} // namespace monitor
