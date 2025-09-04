#include "Client.h"
#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

#define SOCKET_PATH "/tmp/uds_socket"

Client::Client() : sockfd_(-1) {}

Client::~Client() {
    if (sockfd_ >= 0) {
        close(sockfd_);
    }
}

bool Client::connectToServer() {
    struct sockaddr_un server_addr;
    sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd_ < 0) {
        perror("Socket creation failed");
        return false;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    if (connect(sockfd_, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        close(sockfd_);
        sockfd_ = -1;
        return false;
    }
    return true;
}

void Client::run() {
    if (!connectToServer()) return;

    std::cout << "Choose options from below list" << std::endl;
    std::cout << "1. Insert a number\n"
              << "2. Delete a number\n"
              << "3. Print all numbers\n"
              << "4. Delete all numbers\n"
              << "5. Find a number\n"
              << "6. Exit\n";

    int opt = 0;
    std::cin >> opt;
    switch (opt) {
        case 1: handleInsert(); break;
        case 2: handleDelete(); break;
        case 3: handlePrintAll(); break;
        case 4: handleDeleteAll(); break;
        case 5: handleFind(); break;
        case 6: std::cout << "Exiting\n"; break;
        default: std::cout << "Invalid option\n"; break;
    }
}

bool Client::sendMessage(const CLI::common::Message& message) {
    std::cout << "Sending message to server\n";
    if (write(sockfd_, &message, sizeof(message)) < 0) {
        perror("Write failed");
        return false;
    }
    return true;
}

bool Client::readFull(void* buffer, size_t size) {
    size_t total_read = 0;
    char* buf = static_cast<char*>(buffer);

    while (total_read < size) {
        ssize_t bytes = read(sockfd_, buf + total_read, size - total_read);

        if (bytes == 0) {
            std::cerr << "[readFull] Peer closed connection\n";
            return false;
        } else if (bytes < 0) {
            if (errno == EINTR) continue;
            std::cerr << "[readFull] Read error: " << strerror(errno) << "\n";
            return false;
        }

        total_read += bytes;
    }

    return true;
}

int Client::readPositiveNumber() {
    int num;
    std::cin >> num;
    while (num < 0) {
        std::cout << "Please enter a positive number: ";
        std::cin >> num;
    }
    return num;
}

void Client::handleInsert() {
    int num = readPositiveNumber();
    CLI::common::Message msg(num, CLI::common::command::Insert);
    sendMessage(msg);
    handlePrintAll();
}

void Client::handleDelete() {
    int num = readPositiveNumber();
    CLI::common::Message msg(num, CLI::common::command::DeleteOne);
    sendMessage(msg);
    handlePrintAll();
}

void Client::handleDeleteAll() {
    CLI::common::Message msg(-1, CLI::common::command::DeleteAll);
    sendMessage(msg);
    handlePrintAll();
}

void Client::handleFind() {
    int num = readPositiveNumber();
    CLI::common::Message msg(num, CLI::common::command::Find);
    sendMessage(msg);

    uint32_t found = 0;
    if (readFull(&found, sizeof(found))) {
        if (found) std::cout << "Found\n";
        else std::cout << "Not Found\n";
    }
}

void Client::handlePrintAll() {
    CLI::common::Message msg(-1, CLI::common::command::PrintAll);
    sendMessage(msg);

    uint32_t count = 0;
    if (!readFull(&count, sizeof(count))) return;

    std::vector<int> numbers(count);
    if (!readFull(numbers.data(), count * sizeof(int))) return;

    for (int n : numbers) {
        std::cout << "Received: " << n << "\n";
    }
}
