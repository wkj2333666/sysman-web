#pragma once
#define MYLIB_API

#include <cstdlib>

MYLIB_API extern "C" void get_utc_time(char * buf, size_t buf_size);
using get_utc_time_t = void(*)(char *, size_t);
