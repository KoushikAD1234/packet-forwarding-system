#include "packet/ethernet.hpp"

#include <iomanip>
#include <sstream>

namespace router 
{
    bool EthernetParser::parser(const uint8_t* data, size_t length, EthernetHeader& header)
    {
        if(data == nullptr || length < HEADER_SIZE) return false;

        for(size_t i=0; i<6; i++) 
        {
            header.destination_mac[i] = data[i];
            header.source_mac[i] = data[i+6];
        }

        // EtherType is stored in network byte order (big-endian).
        header.etherType =
            (static_cast<uint16_t>(data[12]) << 8) |
            static_cast<uint16_t>(data[13]);

        return true;
    }

    string EthernetParser::formatMac(const array<uint8_t, 6>& mac)
    {
        ostringstream output;
        output << hex << setfill('0');

            for (size_t i = 0; i < mac.size(); ++i) {
            if (i != 0) {
                output << ":";
            }

            output << setw(2)
                << static_cast<unsigned int>(mac[i]);
        }

        return output.str();
    }
}