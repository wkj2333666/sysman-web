#include <iostream>
#include "server.hpp"

int main() {
    // install SIGINT handler
    struct sigaction sa{};
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);

    Server server("127.0.0.1", 8080);
    // infinite loop, until receive SIGINT
    server.run();

    return 0;
}
