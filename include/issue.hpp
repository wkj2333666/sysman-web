#pragma once

void get_issue_info(char * buf);
using get_issue_info_t = void(*)(char *);

extern "C" void module_func(char *);
using module_func_t = get_issue_info_t;
