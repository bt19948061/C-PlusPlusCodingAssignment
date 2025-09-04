#include "daemon.h"

int main() {
    DaemonApp::Daemon daemon;
    // daemon.daemonize();  // Uncomment to run as background service
    daemon.run();
    return 0;
}

