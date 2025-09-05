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
    server.run();

    std::cout << "Server shut down gracefully." << std::endl;
    return 0;
}
