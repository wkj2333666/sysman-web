#pragma once
#include <string>
#include <sstream>

extern const char* const ok_response;
extern const char* const bad_request_response;
extern const char* const not_found_response_template;
extern const char* const bad_method_response_template;

std::string render_ok(std::stringstream& content);
std::string render_not_found(std::string& url);
std::string render_bad_method(std::string& method);
