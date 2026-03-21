#pragma once

#include <quantum/server/reqres/handler_factory.hpp>
#include "system_api.hpp"
#include "data_api.hpp"

namespace photon::server::reqres {

    class PhotonHandlerFactory : public quantum::server::reqres::HandlerFactory {
    public:
        using HandlerFactory::HandlerFactory;

    protected:
        Poco::Net::HTTPRequestHandler* createHandler(
            const std::string& uri,
            const Poco::Net::HTTPServerRequest& request) override
        {
            if (uri.find("/system") == 0) {
                return new handler::SystemApiHandler(m_config, m_server);
            }

            if (uri.find("/data") == 0) {
                return new handler::DataApiHandler(m_config, m_server);
            }
            return nullptr;
        }
    };
}