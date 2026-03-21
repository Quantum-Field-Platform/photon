#pragma once

#include <Poco/Net/HTTPRequestHandler.h>
#include <quantum/config.hpp>

namespace quantum::server::reqres {
    class RestHttpsServer;
}

namespace photon::server::reqres::handler {

    class SystemApiHandler : public Poco::Net::HTTPRequestHandler {
    public:
        SystemApiHandler(std::shared_ptr<quantum::Config> config, quantum::server::reqres::RestHttpsServer* server);
        void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response) override;

    private:
        std::shared_ptr<quantum::Config> m_config;
        quantum::server::reqres::RestHttpsServer* m_server;
    };

}