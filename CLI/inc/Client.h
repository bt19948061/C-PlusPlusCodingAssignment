#ifndef CLIENT_H
#define CLIENT_H

#include <vector>
#include <string>
#include "Message.h"

class Client {
public:
    Client();
    ~Client();

    bool connectToServer();
    void run();

private:
    int sockfd_;

    bool sendMessage(const CLI::common::Message& message);
    bool readFull(void* buffer, size_t size);

    void handleInsert();
    void handleDelete();
    void handleDeleteAll();
    void handleFind();
    void handlePrintAll();

    int readPositiveNumber();
};

#endif // CLIENT_H
