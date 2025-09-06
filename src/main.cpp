#include "server.hpp"
#include <exception>

Server server("127.0.0.1", 8080);

void fatal_exit() {
    std::cout << "Fatal error occurred. Closing socket..." << std::endl;
    server.close_socket();
    std::cout << "Socket closed." << std::endl;
    std::_Exit(1);
}

int main() {
    // install SIGINT handler
    struct sigaction sa{};
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);

    // set terminate
    std::set_terminate(fatal_exit);

    // infinite loop, until receive SIGINT
    server.run();

    return 0;
}
