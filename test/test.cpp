#include <dlfcn.h>
#include <iostream>

#include "time.hpp"

int main() {
    void *libtime = dlopen("./libtime.so", RTLD_LAZY);
    if (!libtime) {
        std::cerr << "dlopen failed: " << dlerror() << "\n";
        return 1;
    }
    get_utc_time_t get_utc_time =
        (get_utc_time_t)dlsym(libtime, "get_utc_time");
    if (!get_utc_time) {
        std::cerr << "dlsym failed: " << dlerror() << "\n";
        dlclose(libtime);
        return 1;
    }

    char *utc_time = new char[128];
    get_utc_time(utc_time, 128);
    std::cout << utc_time << std::endl;
    delete[] utc_time;

    dlclose(libtime);
    return 0;
}
