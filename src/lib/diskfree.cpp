#include <cstdio>
#include <cstring>
#include <string>

#include "diskfree.hpp"
#include "issue.hpp"

void get_diskfree_info(char* buf) {
    constexpr const char *cmd = "df -h";
    FILE * subprocess = popen(cmd, "r");

    std::string output;
    char sp_buf[128];
    while (fgets(sp_buf, 128, subprocess)) {
        output += sp_buf;
    }
    pclose(subprocess);
    
    strcpy(buf, output.c_str());
}

void module_func(char *buf) {
    get_diskfree_info(buf);
}
