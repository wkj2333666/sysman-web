#include <dlfcn.h>

#include "server.hpp"

void Server::handle_module_request(const std::string &module,
                                   const std::string &method, int conn_fd) {
    if (method == "POST") {
        load_module(module);
        response_ok(conn_fd,
                    std::format("Module {} loaded successfully!", module));
    } else if (method == "DELETE") {
        unload_module(module);
        response_ok(conn_fd,
                    std::format("Module {} unloaded successfully!", module));
    } else {
        response_bad_method(conn_fd, method);
    }
}

void Server::load_module(const std::string &module) {
    if (module_table.find(module) != module_table.end())
        return;

    void *lib_module =
        dlopen(std::format("./lib{}.so", module).c_str(), RTLD_LAZY);
    if (!lib_module) {
        std::cerr << "dlopen failed: " << dlerror() << "\n";
        return;
    }

    module_table[module] = lib_module;
}

void Server::unload_module(const std::string &module) {
    if (module_table.find(module) == module_table.end())
        return;

    dlclose(module_table[module]);
    module_table.erase(module);
}

void Server::unload_all_modules() {
    for (auto &pair : module_table) {
        dlclose(std::get<1>(pair));
    }
}
