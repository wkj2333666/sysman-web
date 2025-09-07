## Sysman Web
A web server to present some basic information of your system
The project is written in Arch Linux, x86_64 architecture, and doesn't implement cross-flatform. So some behaviors may be different on other platforms.

### build
The project is written in cpp, built with cmake
```bash
mkdir build
cd build

cmake .. -DCMAKE_BUILD_TYPE=Release
# or build a debug version
cmake .. -DCMAKE_BUILD_TYPE=Debug

make
```

### run
The server can be run directly, or run by make if this way is preferred
```bash
cd build
make run
```
The main() function will enter an infinite loop, so the server will run until it receives a SIGINT. Then the server will release resources and exit gracefully.

### API
The server listens to localhost:8080 by default, which can be modified in src/main.cpp

This server has following available API:
- GET /: greeting page
- GET /help: API help
- POST /{module-name}: load a module
- DELETE /{module-name}: unload a module
- GET /{module-name}: if the module has been loaded, you can use the module via this API

This server has 4 available modules:
- time: get UTC time of the server
- issue: get the release info of the OS of the server
- process: get the info of running processes of the server
- diskfree: get the disk usage info of the server
