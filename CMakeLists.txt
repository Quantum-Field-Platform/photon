cmake_minimum_required(VERSION 3.10)

project(photon
        VERSION 1.0.1
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_library(QUANTUM_LIB NAMES quantum REQUIRED)
find_package(Threads REQUIRED)
find_package(spdlog REQUIRED)
find_package(Poco REQUIRED COMPONENTS Net NetSSL Crypto Util Foundation)

set(SOURCES
        main.cpp
        src/rest_api_server/handlers/system_api.cpp
        src/rest_api_server/handlers/data_api.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${QUANTUM_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        ${QUANTUM_LIB}
        Threads::Threads
        spdlog::spdlog
        Poco::NetSSL
        Poco::Net
        Poco::Crypto
        Poco::Util
        Poco::Foundation
)

install(TARGETS ${PROJECT_NAME} DESTINATION bin)

message(STATUS "--------------------------------------------")
message(STATUS "Photon Build Configuration:")
message(STATUS "Build System: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Quantum Lib:  ${QUANTUM_LIB}")
message(STATUS "Poco Found:   ${Poco_FOUND}")
message(STATUS "--------------------------------------------")