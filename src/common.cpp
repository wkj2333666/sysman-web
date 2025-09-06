#include "server.hpp"
#include <cctype>
#include <format>
#include <unistd.h>

/* HTTP response and header for a successful request.*/
constexpr const char *ok_response = "HTTP/1.0 200 OK\n"
                                    "Content-type: text/html\n"
                                    "\n";

/* HTTP response, header, and body, indicating that we didn’tunderstand the
 * request. */
constexpr const char *bad_request_response =
    "HTTP/1.0 400 Bad Request\n"
    "Content-type: text/html\n"
    "\n"
    "<html>\n"
    "<body>\n"
    "<h1>400 Bad Request</h1>\n"
    "<p>This server did not understand your request.</p>\n"
    "</body>\n"
    "</html>\n";

/* HTTP response, header, and body template, indicating that the requested
 * document was not found. */
constexpr const char *not_found_response_template =
    "HTTP/1.0 404 Not Found\n"
    "Content-type: text/html\n"
    "\n"
    "<html>\n"
    "<body>\n"
    "<h1>404 Not Found</h1>\n"
    "<p>The requested URL {} was not found on this server.</p>\n"
    "</body>\n"
    "</html>\n";

/* HTTP response, header, and body template, indicating that the method was not
 * understood. */
constexpr const char *bad_method_response_template =
    "HTTP/1.0 501 Method Not Implemented\n"
    "Content-type: text/html\n"
    "\n"
    "<html>\n"
    "<body>\n"
    "<h1>501 Method Not Implemented</h1>\n"
    "<p>The method {} is not implemented by this server.</p>\n"
    "</body>\n"
    "</html>\n";

// Internal Server Error
constexpr const char *internal_error_template =
    "HTTP/1.1 500 Internal Server Error\n"
    "Content-Type: text/html; Content-Length: 123\n"
    "\n"
    "<!doctype html>\n"
    "<html>\n"
    "<head><title>500 Internal Server Error</title></head>\n"
    "<body>\n"
    "<h1>500 Internal Server Error</h1>\n"
    "<p>The server was unable to complete your request. Please try again "
    "later.</p>\n"
    "<p>Error message: {}</p>\n"
    "</body>\n"
    "</html>\n";

constexpr const char *api_help = 
    "This server has following available APIs:\n"
    "GET /: greeting page\n"
    "GET /help: API help\n"
    "POST /\{module-name}: load a module\n"
    "DELETE /\{module-name}: unload a module\n"
    "GET /\{module-name}: if the module has been loaded, you can use the module via this API\n"
    "----------------------------------------\n"
    "This server has 4 available modules:\n"
    "time: get UTC time of the server\n"
    "issue: get the release info of the OS of the server\n"
    "process: get the info of running processes of the server\n"
    "diskfree: get the disk usage info of the server\n";

std::string render_ok(std::stringstream &content) {
    std::string html = ok_response;
    html += "<html>\n"
            "<body>\n"
            "<h1>200 OK</h1>\n";
    std::string buf;
    while (std::getline(content, buf)) {
        (html += "<p>") += buf += "</p>\n";
    }

    html += "</body>\n"
            "</html>\n";
    return html;
}

std::string render_not_found(const std::string &url) {
    return std::format(not_found_response_template, url);
}

std::string render_bad_method(const std::string &method) {
    return std::format(bad_method_response_template, method);
}

std::string render_internal_error(const std::string &msg) {
    return std::format(internal_error_template, msg);
}

std::string trim(const std::string &origin) {
    size_t begin = 0;
    size_t end = origin.size();
    while (begin != end && std::isspace(origin[begin]))
        begin++;

    // all whitespace
    if (begin == end)
        return "";

    while (begin != end && std::isspace(origin[end - 1]))
        end--;

    return origin.substr(begin, end - begin);
}

void response_bad_method(int conn_fd, const std::string &method) {
    std::string response = render_bad_method(method);
    write(conn_fd, response.c_str(), response.size() * sizeof(char));
}

void response_not_found(int conn_fd, const std::string &url) {
    std::string response = render_not_found(url);
    write(conn_fd, response.c_str(), response.size() * sizeof(char));
}

void response_ok(int conn_fd, const std::string &content) {
    std::stringstream content_stream(content);
    std::string response = render_ok(content_stream);
    write(conn_fd, response.c_str(), response.size() * sizeof(char));
}

void response_internal_error(int conn_fd, const std::string &msg) {
    std::string response = render_internal_error(msg);
    write(conn_fd, response.c_str(), response.size() * sizeof(char));
}

void response_help(int conn_fd) {
    std::stringstream api_help_stream(api_help);
    std::string response = render_ok(api_help_stream);
    write(conn_fd, response.c_str(), response.size() * sizeof(char));
}
