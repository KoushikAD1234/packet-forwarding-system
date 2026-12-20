#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

using namespace std;

/*
    Ethernet header contains: [ Total Size of Ethernet Header : 14 bytes ]
    1. Destination Mac. [ 6 bytes ]
    2. Source Mac. [ 6 bytes ]
    3. EtherType. [ 2 bytes ] - tells what protocol is encapsulated inside the ethernet frame.
    4. Payload. [ Variable length]\
    

    EtherType	Protocol
    0x0800	    IPv4
    0x86DD	    IPv6
    0x0806	    ARP
    0x8100	    VLAN-tagged Ethernet
*/

namespace router
{
    struct EthernetHeader 
    {
        // mac address contains 6 byte address: and 1 bytes = 8 bit
        // so here, uint8_t means 8 bit variable in eah index so : 
        // 1 bytes(8bit) * 6(size of arr) = 6 bytes

        array<uint8_t, 6> destination_mac{};
        array<uint8_t, 6> source_mac{};
        uint16_t etherType{}; // etherType is of 2 byte.
    };

    class EthernetParser 
    {
        public:
            static constexpr std::size_t HEADER_SIZE = 14;

            static bool parser(const uint8_t* data, size_t length, EthernetHeader& header);
            static string formatMac(const array<uint8_t, 6>& mac);
    };
}