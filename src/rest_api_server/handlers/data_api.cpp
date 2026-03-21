#include "include/photon/rest_api_server/handlers/data_api.hpp"
#include <quantum/server/reqres/rest_https_server.hpp>
#include <Poco/Net/HTTPServerRequest.h>
#include <Poco/Net/HTTPServerResponse.h>
#include <Poco/Net/HTTPResponse.h>
#include <Poco/Net/HTTPBasicCredentials.h>
#include <ostream>
#include <ctime>

namespace photon::server::reqres::handler {

    DataApiHandler::DataApiHandler(std::shared_ptr<quantum::Config> config, quantum::server::reqres::RestHttpsServer* server)
        : m_config(std::move(config)), m_server(server) {
    }

    void DataApiHandler::handleRequest(Poco::Net::HTTPServerRequest& request, Poco::Net::HTTPServerResponse& response) {
        if (const Poco::Net::HTTPBasicCredentials credentials(request); !m_server->authorize(credentials.getUsername(), credentials.getPassword())) {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_UNAUTHORIZED);
            response.set("WWW-Authenticate", "Basic realm=\"Photon Data API\"");
            response.setContentType("application/json");

            std::ostream& ostr = response.send();
            ostr << R"({"error": "Unauthorized", "message": "Access denied to Quantum Field data"})";
            return;
        }

        if (const std::string method = request.getMethod(); method == Poco::Net::HTTPRequest::HTTP_GET) {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_OK);
            response.setContentType("application/json");
            handleGet(response.send());
        }
        else if (method == Poco::Net::HTTPRequest::HTTP_POST) {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_OK);
            response.setContentType("application/json");
            handlePost(request, response.send());
        }
        else {
            response.setStatus(Poco::Net::HTTPResponse::HTTP_METHOD_NOT_ALLOWED);
            response.setContentType("application/json");
            std::ostream& ostr = response.send();
            ostr << R"({"error": "Method not allowed", "allowed": ["GET", "POST"]})";
        }
    }

    void DataApiHandler::handleGet(std::ostream& ostr) const
    {
        int retries = m_config->get<int>("resilience/maxRetries", 0);

        ostr << "{"
             << R"("timestamp": )" << std::time(nullptr) << ","
             << R"("data_source": "QuantumField_Sensors",)"
             << R"("status": "stable",)"
             << R"("resilience_level": )" << retries
             << "}";
    }

    void DataApiHandler::handlePost(Poco::Net::HTTPServerRequest& request, std::ostream& ostr) {
        ostr << R"({"result": "command_received", "execution": "pending"})";
    }

}