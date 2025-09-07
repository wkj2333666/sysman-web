#include <csignal>
#include <unistd.h>
#include <iostream>

#include "server.hpp"

Server server("127.0.0.1", 8080);

void sigabrt_cleanup(int signo) {
    std::cout << "Aborting. Closing socket..." << std::endl;
    server.close_socket();
    signal(SIGABRT, SIG_DFL);
    kill(getpid(), SIGABRT);
}

int main() {
    // install SIGINT handler
    struct sigaction sa{};
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);

    // install SIGABRT handler
    signal(SIGABRT, sigabrt_cleanup);

    // infinite loop, until receive SIGINT
    server.run();

    return 0;
}
