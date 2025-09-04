#ifndef DAEMON_H
#define DAEMON_H

#include <set>
#include <vector>

namespace DaemonApp {

class Daemon {
public:
    Daemon();
    ~Daemon();

    void run();
    void daemonize();

private:
    int server_fd_;
    std::set<int> number_store_;

    int setupServerSocket();
    void removeSocketFile();

   void handleClientActivity(std::vector<int>& clients, fd_set& read_fds);
    bool handleRead(int client_fd);
    void handlePrintAll(int client_fd);
    void handleFind(int num, int client_fd);
};

} // namespace DaemonApp

#endif // DAEMON_H
