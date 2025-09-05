#pragma once
#include <sstream>
#include <string>
#include <csignal>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <map>

#include "ThreadPool.hpp"

extern const char *const ok_response;
extern const char *const bad_request_response;
extern const char *const not_found_response_template;
extern const char *const bad_method_response_template;

std::string render_ok(std::stringstream &content);
std::string render_not_found(std::string &url);
std::string render_bad_method(std::string &method);
std::string trim(std::string &origin);

void sigint_handler(int signo);

class Server {
    ThreadPool<22> pool;
    int sock_fd;
    using ModuleTable = std::map<std::string, void *>;
    ModuleTable module_table;

    static void handle_request(int conn_fd);
    void unload_all_modules();

  public:
    Server(const char *ip_addr, unsigned port);
    ~Server();

    void run();
    static bool stop;
};
