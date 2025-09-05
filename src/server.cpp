#include "server.hpp"
#include <unistd.h>

Server::Server(const char *ip_addr, unsigned port) : pool(), sock_fd(0) {
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0)
        throw std::system_error(errno, std::system_category(),
                                "Failed to create socket");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip_addr, &addr.sin_addr);

    if (bind(sock_fd, (sockaddr *)&addr, sizeof(addr)) < 0) {
        close(sock_fd);
        throw std::system_error(errno, std::system_category(),
                                "Failed to bind socket");
    }

    if (listen(sock_fd, 10) < 0) {
        throw std::system_error(errno, std::system_category(),
                                "Failed to listen");
    }

    std::cout << std::format("Listening on {}:{}", ip_addr, port) << std::endl;
}

Server::~Server() {
    close(sock_fd);
}

void Server::run() {
    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);

        int conn_fd = accept(sock_fd, (sockaddr*)&client_addr, &client_len);
        if (conn_fd < 0) {
            perror("accept");
            continue;
        }

        pool.submit([conn_fd]() {
            handle_request(conn_fd);
        });
    }
}

void Server::handle_request(int conn_fd) {
    // do something

    close(conn_fd);
}
