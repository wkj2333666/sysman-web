#pragma once
#include <arpa/inet.h>
#include <csignal>
#include <map>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "ThreadPool.hpp"

extern const char *const ok_response;
extern const char *const bad_request_response;
extern const char *const not_found_response_template;
extern const char *const bad_method_response_template;
extern const char *const internal_error_template;
extern const char *const api_help;

std::string render_ok(std::stringstream &content);
std::string render_not_found(const std::string &url);
std::string render_bad_method(const std::string &method);
std::string render_internal_error(const std::string &msg);
void response_bad_method(int conn_fd, const std::string &method);
void response_not_found(int conn_fd, const std::string &url);
void response_ok(int conn_fd, const std::string &content);
void response_internal_error(int conn_fd, const std::string &msg);
void response_help(int conn_fd);

std::string trim(const std::string &origin);
void sigint_handler(int signo);

class ServerInternalError : public std::runtime_error {
  public:
    ServerInternalError(const char *msg) : std::runtime_error(msg) {}
    ServerInternalError(const std::string &msg) : std::runtime_error(msg) {}
};

class Server {
    ThreadPool<22> pool;
    int sock_fd;
    using ModuleTable = std::map<std::string, void *>;
    ModuleTable module_table;

    // May throw ServerInternalError
    void handle_request(int conn_fd) noexcept;
    void handle_module_request(const std::string &module,
                               const std::string &method, int conn_fd);
    void router(const std::string &url, const std::string &method, int conn_fd);

    void use_module(int conn_fd, const std::string &module);
    void load_module(const std::string &module);   // guarantee module is valid
    void unload_module(const std::string &module); // same as above
    void unload_all_modules();

  public:
    Server(const char *ip_addr, unsigned port);
    ~Server();

    void run() noexcept;
    static bool stop;

    // Should only be called when receiving SIGABRT. This function
    // means that the server can not run anymore and it must close
    // its socket before the whole process aborted.
    // But in normal case, the deconstructor will be called, so
    // the socket will be closed automatically and this function
    // MUST NOT be called!
    void close_socket() const noexcept;
};
