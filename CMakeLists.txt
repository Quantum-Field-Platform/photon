cmake_minimum_required(VERSION 3.10)

# Project metadata
project(photon
VERSION 1.0.0
LANGUAGES CXX)

# Force C++17 or higher
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- NUOVA SEZIONE: Ricerca della libreria Quantum ---
# Cerchiamo la libreria 'quantum'. Yocto la renderà disponibile nel sysroot.
find_library(QUANTUM_LIB NAMES quantum REQUIRED)
# Cerchiamo il path degli header
#find_path(QUANTUM_INCLUDE_DIR NAMES quantum/quantum.hpp REQUIRED)

# Source files
set(SOURCES
main.cpp
)

# Define the executable
add_executable(${PROJECT_NAME} ${SOURCES})

# --- NUOVA SEZIONE: Collegamento libreria e header ---
target_include_directories(${PROJECT_NAME} PRIVATE ${QUANTUM_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE ${QUANTUM_LIB})

# Installation rules
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# Print some info during configuration
message(STATUS "Build System: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Quantum Lib:  ${QUANTUM_LIB}")
message(STATUS "Quantum Inc:  ${QUANTUM_INCLUDE_DIR}")