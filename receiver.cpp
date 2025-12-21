#include <arpa/inet.h>
#include <iostream>
#include <unistd.h>
#include <vector>
#include <string>

#include "bitvec.h"
#include "crc16.h"
#include "manchester.h"
#include "netutil.h"

#define PORT 5000

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        return 1;
    }
    if (listen(server_fd, 1) < 0)
    {
        perror("Listen failed");
        return 1;
    }

    std::cout << "Receiver started. Waiting for sender..." << std::endl;

    client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if (client_fd < 0)
    {
        perror("Accept failed");
        return 1;
    }

    std::cout << "Sender connected." << std::endl;

    int frame_count = 0;
    while (true)
    {
        uint32_t len;
        if (recv_all(client_fd, &len, sizeof(len)) <= 0)
        {
            std::cout << "Sender disconnected.\n";
            break;
        }

        std::vector<uint8_t> buf(len);
        if (recv_all(client_fd, buf.data(), len) <= 0)
        {
            std::cout << "Sender disconnected.\n";
            break;
        }

        frame_count++;

        // Unpack Manchester-encoded frame
        BitVec rx = BitVec::unpack(buf.data(), buf.size());
        BitVec decoded;
        if (!manchester_decode(rx, decoded))
        {
            std::cout << "Frame " << frame_count << ": Manchester error detected. Frame dropped.\n";
            continue;
        }

        // Frame must have at least 16 bits for CRC
        if (decoded.size() < 16)
        {
            std::cout << "Frame " << frame_count << ": Too short. Frame skipped.\n";
            continue;
        }

        size_t msg_bits_count = decoded.size() - 16;

        // Extract message bits
        BitVec msg_bits;
        for (size_t i = 0; i < msg_bits_count; ++i)
            msg_bits.push(decoded[i]);

        // Extract CRC bits
        BitVec crc_bits;
        for (size_t i = msg_bits_count; i < decoded.size(); ++i)
            crc_bits.push(decoded[i]);

        // Convert message bits to bytes for CRC
        std::vector<uint8_t> msg_bytes = msg_bits.pack();

        // Convert CRC bits to uint16_t
        uint16_t received_crc = 0;
        for (int i = 0; i < 16; ++i)
            received_crc = (received_crc << 1) | crc_bits[i];

        // Compute CRC over message bytes
        uint16_t computed_crc = crc16_ccitt(msg_bytes.data(), msg_bytes.size());

        if (received_crc == computed_crc)
            std::cout << "Frame " << frame_count << ": CRC check PASSED.\n";
        else
            std::cout << "Frame " << frame_count << ": CRC check FAILED.\n";

        // Convert message bytes to string
        std::string msg;
        for (uint8_t c : msg_bytes)
            msg.push_back(c);

        std::cout << "Message received: " << msg << std::endl;

        if (msg == "EXIT")
        {
            std::cout << "EXIT received. Closing receiver.\n";
            break;
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}
