#include <dlfcn.h>
#include <format>
#include <iostream>
#include <map>
#include <string>
#include <sys/types.h>
#include <system_error>
#include <tuple>
#include <unistd.h>

#include "server.hpp"

bool Server::stop = false;

Server::Server(const char *ip_addr, unsigned port)
    : pool(), sock_fd(0), module_table() {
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

Server::~Server() { close(sock_fd); }

void Server::run() noexcept {
    // init and launch pool!
    pool.set_module_table(&module_table);
    pool.start();

    while (!stop) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);

        int conn_fd = accept(sock_fd, (sockaddr *)&client_addr, &client_len);
        if (conn_fd < 0) {
            // graceful exit
            if (errno != EINTR) {
                perror("accept");
            }
            continue;
        }
#ifdef DEBUG
        std::cout << "Received socket with conn_fd: " << conn_fd << std::endl;
#endif // DEBUG

        pool.submit([conn_fd, this]() { handle_request(conn_fd); });
    }
    // shutdown
    std::cout << "Shutting down server gracefully..." << std::endl;
    pool.stop();
    unload_all_modules();
    std::cout << "Server shut down gracefully." << std::endl;
}

void Server::handle_request(int conn_fd) noexcept {
    char *buffer = new char[1024];
    try {
        // read request
        ssize_t request_size = read(conn_fd, buffer, 1023);
        if (request_size <= 0) {
            throw ServerInternalError(std::format(
                "Failed to read request of connection {}", conn_fd));
        }
        buffer[request_size] = 0;

#ifdef DEBUG
        std::cout << std::format("\nGot request:\n{}", buffer) << std::endl;
#endif // DEBUG

        // parse request
        std::stringstream request_stream(buffer);
        std::string method, url, http_version;
        std::map<std::string, std::string> request_headers;
        std::string request_body;

        request_stream >> method >> url >> http_version;
        // drop the <CR> after request line
        std::string tmp;
        std::getline(request_stream, tmp);

        // parse request head
        while (std::getline(request_stream, tmp)) {
            if (!tmp.empty() && tmp.back() == '\r')
                // remove the '\r' at the end of each line
                tmp.pop_back();
            if (tmp.empty())
                break;

            auto pos = tmp.find(":");
            if (pos != std::string::npos) {
                std::string key = tmp.substr(0, pos);
                std::string value = tmp.substr(pos + 1);
                request_headers[trim(key)] = trim(value);
            }
        }

        // read request body according to Content-Length
        if (request_headers.count("Content-Length")) {
            int len = std::stoi(request_headers["Content-Length"]);
            request_body.resize(len);
            request_stream.read(&request_body[0], len);
        }

#ifdef DEBUG
        std::string head_fmt;
        for (auto &pair : request_headers) {
            ((head_fmt += std::get<0>(pair)) += ": ") += std::get<1>(pair) +=
                "\n";
        }
        std::cout << std::format("Parsing result:\nmethod: {}\nurl: {}\nHTTP "
                                 "version: {}\nHead:\n{}\nBody:\n{}",
                                 method, url, http_version, head_fmt,
                                 request_body)
                  << std::endl;
#endif // DEBUG

        // router
        router(url, method, conn_fd);

        delete[] buffer;
        close(conn_fd);
    } catch (const ServerInternalError &e) {
        response_internal_error(conn_fd, e.what());

        delete[] buffer;
        close(conn_fd);
    }
}

void sigint_handler(int signo) {
    if (signo == SIGINT) {
        Server::stop = true;
    }
}

void Server::router(const std::string &url, const std::string &method,
                    int conn_fd) {
    if (url == "/") {
        if (method == "GET")
            response_ok(conn_fd, "Hello!\nPlease visit /help to get API help!");
        else
            response_bad_method(conn_fd, method);
    } else if (url == "/help") {
        if (method == "GET")
            response_help(conn_fd);
        else
            response_bad_method(conn_fd, method);
    } else if (url == "/time") {
        handle_module_request("time", method, conn_fd);
    } else if (url == "/issue") {
        handle_module_request("issue", method, conn_fd);
    } else if (url == "/process") {
        handle_module_request("process", method, conn_fd);
    } else if (url == "/diskfree") {
        handle_module_request("diskfree", method, conn_fd);
    } else {
        response_not_found(conn_fd, url);
    }
}

void Server::close_socket() const noexcept {
    close(sock_fd);
}
