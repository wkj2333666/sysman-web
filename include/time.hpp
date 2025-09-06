#pragma once

void get_utc_time(char * buf);
using get_utc_time_t = void(*)(char *);

extern "C" void module_func(char *);
using module_func_t = get_utc_time_t;
