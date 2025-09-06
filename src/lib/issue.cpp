#include <cstdio>
#include <dlfcn.h>

#include "issue.hpp"
#include "server.hpp"

void get_issue_info(char *buf) {
    constexpr const char *issue_path = "/etc/os-release";
    FILE *issue_file = fopen(issue_path, "r");
    if (!issue_file)
        throw ServerInternalError(
            std::format("Failed to open file: {}", issue_path));

    fseek(issue_file, 0, SEEK_END);
    long file_size = ftell(issue_file);
    rewind(issue_file);

    fread(buf, 1, file_size, issue_file);
    buf[file_size] = 0;
    fclose(issue_file);
}

void module_func(char *buf) { get_issue_info(buf); }
