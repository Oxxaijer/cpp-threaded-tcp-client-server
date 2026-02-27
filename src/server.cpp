#include <arpa/inet.h>
#include <atomic>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

static std::string trimNewlines(std::string s) {
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    return s;
}

void handleClient(int clientFd, std::atomic<int>& totalBookings) {
    char buffer[1024];
    std::memset(buffer, 0, sizeof(buffer));

    int bytesRead = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
    if (bytesRead <= 0) {
        close(clientFd);
        return;
    }

    std::string request = trimNewlines(std::string(buffer));
    std::string response;

    if (request == "BOOK") {
        totalBookings.fetch_add(1); // thread-safe increment
        response = "BOOKED";
    } else if (request == "STATUS") {
        response = "TOTAL_BOOKINGS=" + std::to_string(totalBookings.load());
    } else if (request == "QUIT") {
        response = "BYE";
    } else {
        response = "UNKNOWN_COMMAND";
    }

    send(clientFd, response.c_str(), response.size(), 0);
    close(clientFd);
}

int main() {
    const int PORT = 8080;

    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        std::cerr << "Error: socket() failed\n";
        return 1;
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(serverFd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Error: bind() failed\n";
        close(serverFd);
        return 1;
    }

    if (listen(serverFd, 20) < 0) {
        std::cerr << "Error: listen() failed\n";
        close(serverFd);
        return 1;
    }

    std::cout << "Threaded TCP server running on port " << PORT << " (Ctrl+C to stop)\n";

    std::atomic<int> totalBookings{0};

    while (true) {
        socklen_t addrLen = sizeof(address);
        int clientFd = accept(serverFd, (struct sockaddr*)&address, &addrLen);
        if (clientFd < 0) {
            std::cerr << "Error: accept() failed\n";
            continue;
        }

        // Create a new thread per client.
        // detach() means the thread cleans up itself after finishing.
        std::thread(handleClient, clientFd, std::ref(totalBookings)).detach();
    }

    close(serverFd);
    return 0;
}