#pragma once

void get_diskfree_info(char * buf);
using get_diskfree_info_t = void(*)(char *);

extern "C" void module_func(char *);
using module_func_t = get_diskfree_info_t;
