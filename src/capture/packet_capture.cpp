#include "capture/packet_capture.hpp"
#include "packet/ethernet.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace router {

PacketCapture::PacketCapture(const string& interface) {
    char error_buffer[PCAP_ERRBUF_SIZE]{};

    handle_ = pcap_open_live(
        interface.c_str(),
        65535,   // Snapshot length
        1,       // Enable promiscuous mode where supported
        1000,    // Read timeout in milliseconds
        error_buffer
    );

    if (handle_ == nullptr) {
        throw runtime_error(
            "Packet capture initialization failed: " +
            string(error_buffer)
        );
    }

    const int link_type = pcap_datalink(handle_);

    if (link_type != DLT_EN10MB) {
        pcap_close(handle_);
        handle_ = nullptr;

        throw runtime_error(
            "Unsupported link-layer format. "
            "Expected Ethernet (DLT_EN10MB)."
        );
    }

    cout << "Capture initialized on: "
              << interface << '\n';
}

PacketCapture::~PacketCapture() {
    if (handle_ != nullptr) {
        pcap_close(handle_);
    }
}

void PacketCapture::packetCallback(
    unsigned char* user,
    const struct pcap_pkthdr* header,
    const unsigned char* packet
) {
    auto* capture = reinterpret_cast<PacketCapture*>(user);

    (void)capture;

    if (header == nullptr || packet == nullptr) {
        return;
    }

    router::EthernetHeader ethernet{};

    if (!router::EthernetParser::parser(
            packet,
            header->caplen,
            ethernet)) {
        return;
    }

    cout << "\n========== PACKET ==========\n";

    cout << "Captured length: "
              << header->caplen << " bytes\n";

    cout << "Original length: "
              << header->len << " bytes\n";

    cout << "Destination MAC: "
              << router::EthernetParser::formatMac(
                     ethernet.destination_mac)
              << '\n';

    cout << "Source MAC: "
              << router::EthernetParser::formatMac(
                     ethernet.source_mac)
              << '\n';

    cout << "EtherType: 0x"
              << std::hex
              << std::setw(4)
              << std::setfill('0')
              << ethernet.etherType
              << std::dec << '\n';

    cout << "============================\n";
}

void PacketCapture::start(int packet_count) {
    if (handle_ == nullptr) {
        throw std::runtime_error("Capture handle is unavailable");
    }

    std::cout << "Listening for packets...\n";

    const int result = pcap_loop(
        handle_,
        packet_count,
        &PacketCapture::packetCallback,
        reinterpret_cast<unsigned char*>(this)
    );

    if (result == PCAP_ERROR) {
        throw std::runtime_error(pcap_geterr(handle_));
    }
}

}