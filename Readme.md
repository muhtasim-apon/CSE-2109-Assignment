# Data Communication Project

This project implements a simple **TCP-based sender and receiver** system with error detection and simulation features using **CRC-16** and **Manchester encoding**. The system allows injecting different types of errors into frames to simulate noisy channels.

---

## Features

- **Sender**

  - Reads messages from the user.
  - Converts messages into bits and appends **CRC-16** for error detection.
  - Encodes bits using **Manchester encoding**.
  - Supports **multiple error injection types**:
    1. Single bit error
    2. Two isolated bits
    3. Odd number of bits
    4. Burst error
    5. Manual Hamming distance error
  - Sends frames with a length prefix over TCP.
  - Allows sending multiple messages until `EXIT` is entered.

- **Receiver**
  - Listens on a TCP port and accepts a sender connection.
  - Reads frame length and exact data bytes.
  - Performs **Manchester decoding**.
  - Checks CRC to detect errors.
  - Reports CRC success/failure and prints the received message.
  - Skips frames with **Manchester decoding errors**.
  - Handles multiple frames continuously until `EXIT` is received.

---

## Requirements

- Linux or WSL environment
- C++17 compiler (e.g., `g++`)
- Standard libraries (`arpa/inet.h`, `unistd.h`)

---

## Files

- `sender.cpp` – Sender program
- `receiver.cpp` – Receiver program
- `bitvec.h / bitvec.cpp` – Bit vector utility for bit operations
- `crc16.h / crc16.cpp` – CRC-16 CCITT implementation
- `manchester.h / manchester.cpp` – Manchester encoding/decoding
- `error.h / error.cpp` – Error injection functions
- `netutil.h / netutil.cpp` – TCP send/receive helpers

---

## Compilation

```bash
make clean
make

Usage

Run the receiver first:

./receiver


Run the sender in another terminal:

./sender


Send messages:

Enter the message to send.

Choose an error type from the menu.

Inject bit errors (if applicable) or choose 0 for no error.

Continue sending messages until EXIT.

Receiver Output:

Displays CRC status: PASSED or FAILED.

Prints received message.

Skips frames if Manchester decoding fails.

Error Injection Types

Single bit error – flip one bit in the frame.

Two isolated bits – flip two arbitrary bits.

Odd number of bits – flip a list of odd number of bits.

Burst error – flip a contiguous sequence of bits.

Hamming distance >=1 – manually select bit positions to flip.

No error – send the frame intact.

Example Test Run
Receiver started. Waiting for sender...
Sender connected.
Frame 1: CRC check PASSED.
Message received: HELLO
Frame 2: CRC check FAILED.
Message received: H@LLO
Frame 3: Manchester error detected. Frame dropped.

Notes

The receiver does not terminate unless it receives the EXIT message.

Manchester decoding ensures bit-level error detection, so frames with decoding errors are discarded.

CRC-16 is used for additional error detection over the transmitted frame.

Supports multiple messages with proper handling of frame boundaries.

Author

Muhtasim Apon
University of Dhaka
```
