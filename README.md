# Threaded TCP Client–Server (C++)

## Overview
This project implements a TCP client–server system in C++ using POSIX sockets.  
The server accepts incoming connections and processes client commands using a simple request/response protocol.

To support multiple clients concurrently, the server spawns a dedicated thread per connection and uses an atomic counter to maintain consistent shared state across threads.

## Protocol
The client sends a single command string and receives a single response:

- `BOOK`   → `BOOKED`
- `STATUS` → `TOTAL_BOOKINGS=<n>`
- `QUIT`   → `BYE`
- Any other input → `UNKNOWN_COMMAND`

## Architecture
### Components
- `server.cpp`
  - Listens on port `8080`
  - Accepts client connections
  - Handles each connection in its own thread
  - Tracks bookings using `std::atomic<int>`

- `client.cpp`
  - Connects to `127.0.0.1:8080`
  - Sends a command (default `BOOK`, or command-line argument)
  - Prints the server response

### Concurrency and Safety
- Each client is handled in a separate `std::thread`
- The shared booking counter is stored in `std::atomic<int>` to prevent race conditions without a mutex
- Threads are detached after creation to allow the server to continue accepting new clients without blocking

## Build & Run
### Requirements
- macOS/Linux (POSIX sockets)
- C++17+
- g++/clang++ with pthread support

### Compile
```bash
g++ -std=c++17 src/server.cpp -o server
g++ -std=c++17 src/client.cpp -o client
