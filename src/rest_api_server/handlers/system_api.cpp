#include "include/photon/rest_api_server/handlers/system_api.hpp"
#include <quantum/server/reqres/rest_https_server.hpp>
#include <Poco/Net/HTTPServerRequest.h>
#include <Poco/Net/HTTPServerResponse.h>
#include <Poco/Net/HTTPResponse.h>
#include <Poco/Net/HTTPBasicCredentials.h>
#include <ostream>

namespace photon::server::reqres::handler {

    SystemApiHandler::SystemApiHandler(std::shared_ptr<quantum::Config> config, quantum::server::reqres::RestHttpsServer* server)
        : m_config(std::move(config)), m_server(server) {
    }

    void SystemApiHandler::handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response) {
        Poco::Net::HTTPBasicCredentials credentials(request);
        if (!m_server->authorize(credentials.getUsername(), credentials.getPassword())) {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_UNAUTHORIZED);
            response.set("WWW-Authenticate", "Basic realm=\"Photon System API\"");
            response.setContentType("application/json");

            std::ostream& ostr = response.send();
            ostr << R"({"error": "Unauthorized", "message": "Valid credentials required for System API"})";
            return;
        }

        response.setStatus(Poco::Net::HTTPResponse::HTTP_OK);
        response.setContentType("application/json");

        const auto serverName = m_config->get<std::string>("serverName", "Unknown Photon");

        std::ostream& ostr = response.send();
        ostr << "{"
             << R"("api": "system",)"
             << R"("node": ")" << serverName << "\","
             << R"("status": "running",)"
             << R"("platform": "Quantum Field",)"
             << R"("os": "VacuumOS")"
             << "}";
    }

}