/*
 * Project: Photon
 * Copyright (c) 2026 Davide Trezzi
 * License: Creative Commons Attribution-NonCommercial 4.0 International
 */

#include <iostream>
#include <string>
#include <quantum/system.hpp>

int main() {
    const auto info = quantum::system::SystemInfo::getDetails();
    std::cout << "-----------------------------------" << std::endl;
    std::cout << "|       PHOTON APP v.1.0.0        |" << std::endl;
    std::cout << "-----------------------------------" << std::endl;
    std::cout << info.prettyName << std::endl;
    std::cout << "Quantum Library " << info.libVersion << std::endl;
    return 0;
}