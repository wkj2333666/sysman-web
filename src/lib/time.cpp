#include "server.hpp"
#include "time.hpp"
#include <cstring>
#include <fstream>
#include <string>

void get_utc_time(char *buf) {
    std::string utc_path = "/proc/driver/rtc";
    std::ifstream fin(utc_path);
    if (!fin)
        throw ServerInternalError("Failed to get UTC time!");

    std::string rtc_time;
    std::string rtc_date;
    std::string dropped;
    fin >> dropped >> dropped >> rtc_time;
    fin >> dropped >> dropped >> rtc_date;

    std::string result = "UTC time: " + rtc_date + " " + rtc_time;
    std::strncpy(buf, result.c_str(), result.size() * sizeof(char));
    buf[result.size()] = 0;
}

void module_func(char *buf) { get_utc_time(buf); }
