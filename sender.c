#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "crc16.h"
#include "manchester.h"
#include "error_inject.h"

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 4096

void print_usage(const char *program)
{
    printf("Usage: %s <message> [--test <test_type>]\n", program);
    printf("Test types:\n");
    printf("  single_bit    - Inject single bit error\n");
    printf("  two_isolated  - Inject two isolated bit errors\n");
    printf("  odd_errors    - Inject odd number of errors (5 bits)\n");
    printf("  burst_8       - Inject 8-bit burst error\n");
    printf("  burst_17      - Inject 17-bit burst error\n");
    printf("  burst_22      - Inject 22-bit burst error\n");
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        print_usage(argv[0]);
        return 1;
    }

    char *message = argv[1];
    char *test_type = NULL;

    if (argc >= 4 && strcmp(argv[2], "--test") == 0)
    {
        test_type = argv[3];
    }

    printf("=== CRC-16 SENDER (Linux) ===\n");
    printf("Message: \"%s\"\n", message);

    size_t msg_len = strlen(message);

    // Calculate CRC
    uint16_t crc = crc16_calculate((uint8_t *)message, msg_len);
    printf("Calculated CRC: 0x%04X\n", crc);

    // Create data with CRC appended
    size_t data_len = msg_len + 2;
    uint8_t *data_with_crc = (uint8_t *)malloc(data_len);
    memcpy(data_with_crc, message, msg_len);
    data_with_crc[msg_len] = (crc >> 8) & 0xFF;
    data_with_crc[msg_len + 1] = crc & 0xFF;

    // Manchester encode
    uint8_t encoded[BUFFER_SIZE];
    size_t encoded_len;
    manchester_encode(data_with_crc, data_len, encoded, &encoded_len);

    printf("Manchester Encoded Length: %zu bits\n", encoded_len);

    // Inject errors if test mode specified
    if (test_type != NULL)
    {
        printf("Test Mode: %s\n", test_type);

        if (strcmp(test_type, "single_bit") == 0)
        {
            inject_single_bit_error(encoded, encoded_len, 10);
            printf("Injected single bit error at position 10\n");
        }
        else if (strcmp(test_type, "two_isolated") == 0)
        {
            inject_two_isolated_errors(encoded, encoded_len, 10, 50);
            printf("Injected two isolated errors at positions 10 and 50\n");
        }
        else if (strcmp(test_type, "odd_errors") == 0)
        {
            inject_odd_errors(encoded, encoded_len, 5);
            printf("Injected 5 random bit errors\n");
        }
        else if (strcmp(test_type, "burst_8") == 0)
        {
            inject_burst_error(encoded, encoded_len, 20, 8);
            printf("Injected 8-bit burst error starting at position 20\n");
        }
        else if (strcmp(test_type, "burst_17") == 0)
        {
            inject_burst_error(encoded, encoded_len, 20, 17);
            printf("Injected 17-bit burst error starting at position 20\n");
        }
        else if (strcmp(test_type, "burst_22") == 0)
        {
            inject_burst_error(encoded, encoded_len, 20, 22);
            printf("Injected 22-bit burst error starting at position 20\n");
        }
        else
        {
            printf("Unknown test type: %s\n", test_type);
            free(data_with_crc);
            return 1;
        }
    }

    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        free(data_with_crc);
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0)
    {
        perror("Invalid address");
        close(sock);
        free(data_with_crc);
        return 1;
    }

    // Connect
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(sock);
        free(data_with_crc);
        return 1;
    }

    printf("Connected to receiver\n");

    // Send encoded length
    uint32_t net_len = htonl(encoded_len);
    send(sock, &net_len, sizeof(net_len), 0);

    // Send encoded data
    size_t bytes_to_send = (encoded_len + 7) / 8;
    ssize_t sent = send(sock, encoded, bytes_to_send, 0);

    printf("Sent %zd bytes\n", sent);
    printf("Data transmitted successfully!\n");
    printf("======================\n");

    close(sock);
    free(data_with_crc);

    return 0;
}