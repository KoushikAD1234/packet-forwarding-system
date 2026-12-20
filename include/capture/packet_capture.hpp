#pragma once

#include <pcap/pcap.h>
#include <string>

using namespace std;

namespace router
{
    class PacketCapture
    {
        public:
            explicit PacketCapture(const string& interface);
            ~PacketCapture();

            PacketCapture(const PacketCapture&) = delete;
            PacketCapture& operator = (const PacketCapture&) = delete;

            void start(int packet_count);
        
        private:
            static void packetCallback(
                unsigned char* user, 
                const struct pcap_pkthdr* 
                header, const unsigned char* packet
            );

            pcap_t* handle_{nullptr};
    };
}