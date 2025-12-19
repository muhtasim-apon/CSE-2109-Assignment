# CRC-16 Socket Communication with Manchester Encoding

A complete implementation of CRC-16 error detection with TCP socket communication and Manchester encoding in C.

## Features

- ✅ CRC-16-IBM (polynomial 0x8005) error detection
- ✅ Manchester encoding/decoding (1→10, 0→01)
- ✅ TCP socket communication (sender/receiver)
- ✅ Bit-level error injection for testing
- ✅ Multiple test cases for error detection validation

## Project Structure

```
crc16-socket-manchester/
├── src/
│   ├── crc16.c/h           # CRC-16 implementation
│   ├── manchester.c/h      # Manchester encoding/decoding
│   ├── error_inject.c/h    # Error injection functions
│   ├── sender. c            # Client program
│   └── receiver.c          # Server program
├── Makefile                # Build configuration
└── README.md               # This file
```

## Compilation

```bash
make
```

This will create two executables:

- `sender` - Client program
- `receiver` - Server program

To clean build artifacts:

```bash
make clean
```

## Usage

### Step 1: Start the Receiver (Server)

In terminal 1:

```bash
./receiver
```

The receiver will listen on port 8080 and wait for connections.

### Step 2: Run the Sender (Client)

In terminal 2, run sender with different test modes:

#### No Error (Baseline)

```bash
./sender "Hello World"
```

#### Test Case i) Single Bit Error

```bash
./sender "Hello World" --test single_bit
```

#### Test Case ii) Two Isolated Bit Errors

```bash
./sender "Hello World" --test two_isolated
```

#### Test Case iii) Odd Number of Errors

```bash
./sender "Hello World" --test odd_errors
```

#### Test Case iv) Burst Errors

**Burst of 8 bits:**

```bash
./sender "Hello World" --test burst_8
```

**Burst of 17 bits:**

```bash
./sender "Hello World" --test burst_17
```

**Burst of 22 bits:**

```bash
./sender "Hello World" --test burst_22
```

## How It Works

### Data Flow

1. **Sender Side:**

   - Takes message input
   - Calculates CRC-16 checksum
   - Appends CRC to message
   - Encodes (message + CRC) using Manchester encoding
   - Injects errors (if test mode specified)
   - Sends encoded data via TCP socket

2. **Receiver Side:**
   - Receives Manchester encoded data
   - Decodes Manchester encoding
   - Extracts message and CRC
   - Verifies CRC checksum
   - Reports error detection results

### CRC-16 Details

- **Polynomial:** 0x8005 (CRC-16-IBM/ANSI)
- **Initial Value:** 0xFFFF
- **Width:** 16 bits
- **Detection Capabilities:**
  - All single-bit errors
  - All double-bit errors
  - All odd number of errors
  - All burst errors ≤ 16 bits
  - Most burst errors > 16 bits

### Manchester Encoding

| Data Bit | Manchester Code |
| -------- | --------------- |
| 1        | 10              |
| 0        | 01              |

Each data bit is represented by 2 encoded bits, doubling the transmission size.

## Expected Results

### Test Case i) Single Bit Error

- **Expected:** CRC detects error
- **Result:** ✅ FAILED - Error detected

### Test Case ii) Two Isolated Bit Errors

- **Expected:** CRC detects error
- **Result:** ✅ FAILED - Error detected

### Test Case iii) Odd Number of Errors (5 bits)

- **Expected:** CRC detects error
- **Result:** ✅ FAILED - Error detected

### Test Case iv-a) Burst Error of 8 bits

- **Expected:** CRC detects error (< 16 bits)
- **Result:** ✅ FAILED - Error detected

### Test Case iv-b) Burst Error of 17 bits

- **Expected:** CRC might not detect (> 16 bits)
- **Result:** ⚠️ May PASS or FAIL (depends on data pattern)

### Test Case iv-c) Burst Error of 22 bits

- **Expected:** CRC likely won't detect (>> 16 bits)
- **Result:** ⚠️ May PASS (undetected error)

## Technical Notes

- **Platform:** Linux (uses POSIX sockets)
- **Language:** C (C11 standard)
- **Port:** 8080 (TCP)
- **Buffer Size:** 4096 bytes
- **Endianness:** Network byte order for length transmission

## Troubleshooting

### Port Already in Use

```bash
# Find process using port 8080
sudo lsof -i :8080

# Kill the process
kill -9 <PID>
```

### Connection Refused

- Ensure receiver is running before sender
- Check firewall settings
- Verify port 8080 is not blocked

## Author

Created for Computer Networks course - Error Detection assignment

## License

Educational use only
