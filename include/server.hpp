#pragma once
#include <arpa/inet.h>
#include <csignal>
#include <map>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sstream>
#include <sys/socket.h>
#include <unistd.h>

#include "ThreadPool.hpp"

extern const char *const ok_response;
extern const char *const bad_request_response;
extern const char *const not_found_response_template;
extern const char *const bad_method_response_template;

std::string render_ok(std::stringstream &content);
std::string render_not_found(const std::string &url);
std::string render_bad_method(const std::string &method);
void response_bad_method(int conn_fd, const std::string &method);
void response_not_found(int conn_fd, const std::string &url);
void response_ok(int conn_fd, const std::string &content);

std::string trim(const std::string &origin);
void sigint_handler(int signo);

class Server {
    ThreadPool<22> pool;
    int sock_fd;
    using ModuleTable = std::map<std::string, void *>;
    ModuleTable module_table;

    void handle_request(int conn_fd);
    void handle_module_request(const std::string &module, const std::string &method, int conn_fd);
    void router(const std::string &url, const std::string &method, int conn_fd);

    void use_module(int conn_fd, const std::string &module);
    void load_module(const std::string &module); // guarantee module is valid
    void unload_module(const std::string &module); // same as above
    void unload_all_modules();

  public:
    Server(const char *ip_addr, unsigned port);
    ~Server();

    void run() noexcept;
    static bool stop;
};

class ServerInternalError : std::runtime_error{
public:
    ServerInternalError(const char * msg): std::runtime_error(msg) {}
    ServerInternalError(const std::string &msg): std::runtime_error(msg) {}
};
