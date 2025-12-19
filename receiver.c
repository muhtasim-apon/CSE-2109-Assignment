#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "crc16.h"
#include "manchester.h"

#define PORT 8080
#define BUFFER_SIZE 4096

int main()
{
    printf("=== CRC-16 RECEIVER (Linux) ===\n");

    // Create socket
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("Setsockopt failed");
        close(server_sock);
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    // Listen
    if (listen(server_sock, 3) < 0)
    {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("Waiting for connection on port %d...\n", PORT);

    while (1)
    {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0)
        {
            perror("Accept failed");
            continue;
        }

        printf("Client connected!\n");

        // Receive encoded length
        uint32_t net_len;
        ssize_t len_received = recv(client_sock, &net_len, sizeof(net_len), 0);
        if (len_received != sizeof(net_len))
        {
            printf("Failed to receive length\n");
            close(client_sock);
            continue;
        }

        size_t encoded_len = ntohl(net_len);
        printf("Expecting %zu bits\n", encoded_len);

        // Receive encoded data
        uint8_t encoded[BUFFER_SIZE];
        size_t bytes_to_recv = (encoded_len + 7) / 8;
        ssize_t received = recv(client_sock, encoded, bytes_to_recv, 0);

        if (received > 0)
        {
            printf("Received %zd bytes (%zu bits)\n", received, encoded_len);

            // Manchester decode
            uint8_t decoded[BUFFER_SIZE];
            size_t decoded_len;
            manchester_decode(encoded, encoded_len, decoded, &decoded_len);

            printf("Manchester Decoded Length: %zu bytes\n", decoded_len);

            if (decoded_len >= 2)
            {
                // Extract message (exclude last 2 bytes which are CRC)
                size_t msg_len = decoded_len - 2;
                uint8_t *message = (uint8_t *)malloc(msg_len + 1);
                memcpy(message, decoded, msg_len);
                message[msg_len] = '\0';

                printf("Extracted Message: \"%s\"\n", message);

                // Extract received CRC
                uint16_t received_crc = ((uint16_t)decoded[decoded_len - 2] << 8) |
                                        decoded[decoded_len - 1];
                printf("Received CRC: 0x%04X\n", received_crc);

                // Calculate CRC
                uint16_t calculated_crc = crc16_calculate(message, msg_len);
                printf("Calculated CRC: 0x%04X\n", calculated_crc);

                // Verify CRC
                if (crc16_verify(decoded, decoded_len))
                {
                    printf("CRC Check:  ✅ PASSED - No errors detected!\n");
                }
                else
                {
                    printf("CRC Check: ❌ FAILED - Error detected!\n");
                }

                free(message);
            }
            else
            {
                printf("Error: Decoded data too short\n");
            }
        }
        else
        {
            printf("Failed to receive data\n");
        }

        printf("======================\n\n");
        printf("Waiting for next connection...\n");

        close(client_sock);
    }

    close(server_sock);
    return 0;
}