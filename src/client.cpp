#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    const int PORT = 8080;
    const char* SERVER_IP = "127.0.0.1";

    std::string message = "BOOK";
    if (argc >= 2) {
        message = argv[1]; // use command-line argument
    }

    int sockFd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockFd < 0) {
        std::cerr << "Error: socket() failed\n";
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr) <= 0) {
        std::cerr << "Error: inet_pton() failed\n";
        close(sockFd);
        return 1;
    }

    if (connect(sockFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Error: connect() failed\n";
        close(sockFd);
        return 1;
    }

    send(sockFd, message.c_str(), message.size(), 0);

    char buffer[1024];
    std::memset(buffer, 0, sizeof(buffer));
    int bytesRead = recv(sockFd, buffer, sizeof(buffer) - 1, 0);
    if (bytesRead < 0) {
        std::cerr << "Error: recv() failed\n";
        close(sockFd);
        return 1;
    }

    std::cout << "Command: " << message << "\n";
    std::cout << "Response: " << buffer << "\n";

    close(sockFd);
    return 0;
}