#pragma once

#include <Poco/Net/HTTPRequestHandler.h>
#include <quantum/config.hpp>
#include <memory>

namespace quantum::server::reqres {
    class RestHttpsServer;
}

namespace photon::server::reqres::handler {

    class DataApiHandler : public Poco::Net::HTTPRequestHandler {
    public:
        DataApiHandler(std::shared_ptr<quantum::Config> config, quantum::server::reqres::RestHttpsServer* server);
        void handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response) override;

    private:
        std::shared_ptr<quantum::Config> m_config;
        quantum::server::reqres::RestHttpsServer* m_server;

        void handleGet(std::ostream& ostr) const;
        static void handlePost(Poco::Net::HTTPServerRequest& request, std::ostream& ostr);
    };

}