#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <arpa/inet.h>

#include "bitvec.h"
#include "crc16.h"
#include "manchester.h"
#include "error.h"
#include "netutil.h"

#define PORT 5000
#define SERVER_IP "127.0.0.1"

int main()
{
    int sock;
    struct sockaddr_in serv_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Connection failed");
        return 1;
    }

    std::cout << "Connected to receiver." << std::endl;

    while (true)
    {
        std::string msg;
        std::cout << "\nEnter message (or EXIT to quit): ";
        std::getline(std::cin, msg);

        if (msg == "EXIT")
        {
            std::cout << "Exiting sender..." << std::endl;
            break;
        }

        // 1. Convert message to bits
        BitVec data;
        for (unsigned char c : msg)
            for (int b = 7; b >= 0; --b)
                data.push((c >> b) & 1);

        // 2. Compute CRC over packed message bytes
        std::vector<uint8_t> msg_bytes = data.pack();
        uint16_t crc = crc16_ccitt(msg_bytes.data(), msg_bytes.size());

        // 3. Append CRC as bits
        for (int i = 15; i >= 0; --i)
            data.push((crc >> i) & 1);

        // 4. Inject errors BEFORE encoding
        inject_error(data);

        // 5. Manchester encode
        BitVec encoded = manchester_encode(data);

        // 6. Pack and send
        std::vector<uint8_t> tx = encoded.pack();
        uint32_t len = tx.size();

        if (send_all(sock, &len, sizeof(len)) != sizeof(len))
        {
            perror("Send length failed");
            break;
        }
        if (send_all(sock, tx.data(), tx.size()) != (ssize_t)tx.size())
        {
            perror("Send data failed");
            break;
        }

        std::cout << "Frame sent successfully." << std::endl;

        char again;
        std::cout << "Send another message? (y/n): ";
        std::cin >> again;
        std::cin.ignore(); // clear newline

        if (again != 'y' && again != 'Y')
        {
            std::cout << "Exiting sender..." << std::endl;
            break;
        }
    }

    close(sock);
    return 0;
}
