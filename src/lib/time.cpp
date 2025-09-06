#include "time.hpp"
#include "server.hpp"
#include <cstring>
#include <fstream>
#include <string>

void get_utc_time(char * buf, size_t buf_size) {
    std::string utc_path = "/proc/driver/rtc";
    std::ifstream fin(utc_path);
    if (!fin) throw ServerInternalError("Failed to get UTC time!");

    std::string rtc_time;
    std::string rtc_date;
    std::string dropped;
    fin >> dropped >> dropped >> rtc_time;
    fin >> dropped >> dropped >> rtc_date;
    
    std::string result = rtc_date + " " + rtc_time;
    std::strncpy(buf, result.c_str(), buf_size);
    buf[result.size()] = 0;
}

void module_func(char * buf, size_t buf_size) {
    get_utc_time(buf, buf_size);
}
