#include "daemon.h"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <errno.h>
#include "Message.h"

#define SOCKET_PATH "/tmp/uds_socket"
#define MAX_CLIENTS 100

namespace DaemonApp {

Daemon::Daemon() {
    server_fd_ = setupServerSocket();
    std::cout << "Server is listening on: " << SOCKET_PATH << std::endl;
}

Daemon::~Daemon() {
    close(server_fd_);
    removeSocketFile();
}

void Daemon::daemonize() {
    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Fork failed\n";
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        std::cout << "Daemon PID: " << pid << std::endl;
        exit(EXIT_SUCCESS);
    }

    if (setsid() < 0) {
        std::cerr << "setsid failed\n";
        exit(EXIT_FAILURE);
    }

    freopen("/tmp/uds_server.log", "a+", stdout);
    freopen("/tmp/uds_server.log", "a+", stderr);
    fclose(stdin);
}

int Daemon::setupServerSocket() {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    removeSocketFile();

    if (bind(fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (listen(fd, MAX_CLIENTS) < 0) {
        perror("listen");
        close(fd);
        exit(EXIT_FAILURE);
    }

    return fd;
}

void Daemon::removeSocketFile() {
    unlink(SOCKET_PATH);
}

void Daemon::run() {
    std::vector<int> clients;
    fd_set read_fds;

    while (true) {
        FD_ZERO(&read_fds);
        FD_SET(server_fd_, &read_fds);
        int max_fd = server_fd_;

        for (int fd : clients) {
            FD_SET(fd, &read_fds);
            if (fd > max_fd) max_fd = fd;
        }

        int activity = select(max_fd + 1, &read_fds, nullptr, nullptr, nullptr);
        if (activity < 0) {
            perror("select");
            break;
        }

        if (FD_ISSET(server_fd_, &read_fds)) {
            int new_client = accept(server_fd_, nullptr, nullptr);
            if (new_client < 0) {
                perror("accept");
                continue;
            }
            std::cout << "New client connected: FD " << new_client << std::endl;
            clients.push_back(new_client);
        }

        handleClientActivity(clients, read_fds);
    }
}

void Daemon::handleClientActivity(std::vector<int>& clients, fd_set& read_fds) {
    for (auto it = clients.begin(); it != clients.end();) {
        int client_fd = *it;
        if (FD_ISSET(client_fd, &read_fds)) {
            bool success = handleRead(client_fd);
            if (!success) {
                std::cout << "Client disconnected: FD " << client_fd << "\n";
                close(client_fd);
                it = clients.erase(it);
                continue;
            }
        }
        ++it;
    }
}


bool Daemon::handleRead(int client_fd) {
    CLI::common::Message msg;
    ssize_t bytes_received = read(client_fd, &msg, sizeof(msg));

    if (bytes_received == sizeof(msg)) {
        std::cout << "Received num: " << msg.getNumber() << std::endl;
        std::cout << "Command: ";
        switch (msg.getCommand()) {
            case CLI::common::command::Insert:
                std::cout << "Insert\n";
                number_store_.insert(msg.getNumber());
                break;
            case CLI::common::command::DeleteOne:
                std::cout << "DeleteOne\n";
                number_store_.erase(msg.getNumber());
                break;
            case CLI::common::command::PrintAll:
                std::cout << "PrintAll\n";
                handlePrintAll(client_fd);
                break;
            case CLI::common::command::DeleteAll:
                std::cout << "DeleteAll\n";
                number_store_.clear();
                break;
            case CLI::common::command::Find:
                std::cout << "Find\n";
                handleFind(msg.getNumber(), client_fd);
                break;
            default:
                std::cout << "Unknown\n";
        }
    } else if (bytes_received == 0) {
        return false;
    } else {
        std::cerr << "Incomplete or failed read (bytes: " << bytes_received << ")\n";
        return false;
    }

    return true;
}

void Daemon::handlePrintAll(int client_fd) {
    std::vector<int> numbers(number_store_.begin(), number_store_.end());
    uint32_t count = numbers.size();

    write(client_fd, &count, sizeof(count));
    if (!numbers.empty()) {
        write(client_fd, numbers.data(), numbers.size() * sizeof(int));
    }
}

void Daemon::handleFind(int num, int client_fd) {
    int found = number_store_.count(num);
    write(client_fd, &found, sizeof(found));
}

} // namespace DaemonApp
