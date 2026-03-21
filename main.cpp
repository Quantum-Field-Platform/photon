#include <iostream>
#include <string>
#include <condition_variable>
#include <mutex>
#include <csignal>
#include <memory>
#include <quantum/system.hpp>
#include <quantum/config.hpp>
#include <quantum/server/factory.hpp>
#include <quantum/server/reqres/rest_https_server.hpp>
#include "include/photon/rest_api_server/handlers/handler_factory.hpp"

namespace {
    std::condition_variable shutdownCV;
    std::mutex shutdownMutex;
    bool shouldShutdown = false;
}

extern "C" void signalHandler([[maybe_unused]] int signal) {
    {
        std::lock_guard lock(shutdownMutex);
        shouldShutdown = true;
    }
    shutdownCV.notify_all();
}

int main(const int argc, char* argv[]) {
    const auto info = quantum::system::SystemInfo::getDetails();
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "|       PHOTON APP v.1.0.0        |" << std::endl;
    std::cout << "-----------------------------------" << std::endl;

    std::string configPath = "./settings.json";
    if (argc > 1) {
        configPath = argv[1];
    }

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    try {
        const auto config = std::make_shared<quantum::Config>(configPath);
        const auto server = quantum::server::ServerFactory::create(config);
        const auto restServer = dynamic_cast<quantum::server::reqres::RestHttpsServer*>(server.get());
        bool setupSuccess = false;
        if (restServer) {
            const Poco::SharedPtr myFactory =
                new photon::server::reqres::PhotonHandlerFactory(config, restServer);
            setupSuccess = restServer->setup(myFactory);
        } else {
            setupSuccess = server->setup();
        }
        if (setupSuccess) {
            server->start();
            std::cout << "Photon is running. System signals enabled." << std::endl;
            {
                std::unique_lock lock(shutdownMutex);
                shutdownCV.wait(lock, [] { return shouldShutdown; });
            }
            std::cout << "\nShutdown signal received. Cleaning up..." << std::endl;
            server->stop();
        } else {
            std::cerr << "Failed to setup server." << std::endl;
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "CRITICAL ERROR: " << e.what() << std::endl;
        return 1;
    }
    std::cout << "Photon exited cleanly." << std::endl;
    return 0;
}