#pragma once
#include <cstdlib>

void get_utc_time(char * buf, size_t buf_size);
using get_utc_time_t = void(*)(char *, size_t);

extern "C" void module_func(char *, size_t);
using module_func_t = get_utc_time_t;
