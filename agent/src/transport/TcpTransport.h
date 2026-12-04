#pragma once

#include "transport/ITransport.h"
#include <string>
#include <cstdint>

namespace monitor {

class TcpTransport : public ITransport {
public:
    TcpTransport(std::string host, uint16_t port);
    ~TcpTransport() override;

    bool connect() override;
    bool send_line(const std::string& line) override;
    void disconnect() override;

private:
    std::string host_;
    uint16_t    port_;
    int         sock_fd_ = -1;      // Socket descriptor file
};

} // namespace monitor
