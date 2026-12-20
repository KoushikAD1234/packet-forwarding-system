#include "capture/packet_capture.hpp"

#include <iostream>
#include <string>
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr
            << "Usage: ./router <interface> [packet_count]\n";
        return 1;
    }

    const string interface = argv[1];

    int packet_count = 20;

    if (argc >= 3) {
        try {
            packet_count = std::stoi(argv[2]);

            if (packet_count <= 0) {
                throw std::invalid_argument(
                    "Packet count must be positive"
                );
            }
        } catch (const std::exception& e) {
            cerr << "Invalid packet count: "
                      << e.what() << '\n';
            return 1;
        }
    }

    try {
        router::PacketCapture capture(interface);
        capture.start(packet_count);
    } catch (const std::exception& e) {
        cerr << "Router error: "
                  << e.what() << '\n';
        return 1;
    }

    return 0;
}