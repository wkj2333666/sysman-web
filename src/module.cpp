#include <dlfcn.h>
#include <format>

#include "diskfree.hpp"
#include "issue.hpp"
#include "process.hpp"
#include "server.hpp"
#include "time.hpp"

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
    } else if (method == "GET") {
        if (module_table.find(module) != module_table.end()) {
            use_module(conn_fd, module);
        } else {
            response_bad_method(conn_fd, method);
        }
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
        throw ServerInternalError(
            std::format("dlopen failed in module {}: {}", module, dlerror()));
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

void Server::use_module(int conn_fd, const std::string &module) {
    module_func_t loaded_module_func =
        (module_func_t)dlsym(module_table[module], "module_func");
    if (!loaded_module_func) {
        throw ServerInternalError(
            std::format("dlsym failed in module {}: {}", module, dlerror()));
    }

    // alloccate buffer
    char *buffer = new char[409600];
    loaded_module_func(buffer);
    response_ok(conn_fd, buffer);

    delete[] buffer;
}
