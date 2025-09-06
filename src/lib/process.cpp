#include <algorithm>
#include <cctype>
#include <cstring>
#include <dirent.h>
#include <format>
#include <fstream>
#include <grp.h>
#include <pwd.h>
#include <sched.h>
#include <string>
#include <sys/types.h>

#include "process.hpp"
#include "server.hpp"

class ProcInfo {
    std::string pid;
    uid_t uid;
    gid_t gid;

    std::string user;
    std::string group;
    std::string program;
    std::string rss;

    void read_status_file();
    void get_user_by_uid();
    void get_grp_by_gid();

  public:
    ProcInfo(const std::string &_pid);
    ~ProcInfo() {}

    std::string format() const;
};

void ProcInfo::get_user_by_uid() {
    struct passwd *pw = getpwuid(uid);
    user = pw ? pw->pw_name : std::to_string(uid);
}

void ProcInfo::get_grp_by_gid() {
    struct group *grp = getgrgid(gid);
    group = grp ? grp->gr_name : std::to_string(gid);
}

void ProcInfo::read_status_file() {
    std::string status_path = std::format("/proc/{}/status", pid);
    std::ifstream fin(status_path);
    if (!fin)
        throw ServerInternalError(
            std::format("at file {} and line {}: Failed to open file: {}",
                        __FILE__, __LINE__, status_path));

    std::string drop;
    while (fin >> drop && drop != "Name:") {
    }
    fin >> program;
    while (fin >> drop && drop != "Uid:") {
    }
    fin >> uid;
    while (fin >> drop && drop != "Gid:") {
    }
    fin >> gid;
    while (fin >> drop && drop != "VmRSS:") {
    }
    fin >> rss;
    if (rss.empty())
        rss = "0";
}

ProcInfo::ProcInfo(const std::string &_pid)
    : pid(_pid), uid(0), gid(0), user(), group(), program(), rss() {
    read_status_file();
    get_user_by_uid();
    get_grp_by_gid();
}

std::string ProcInfo::format() const {
    return std::format("Program Name: {}\t"
                       "Pid: {}\t"
                       "Uid: {}\t"
                       "User: {}\t"
                       "Gid: {}\t"
                       "Group: {}\t"
                       "VmRSS: {} KB\t\n",
                       program, pid, uid, user, gid, group, rss);
}

std::vector<std::string> get_pid_vector() {
    constexpr const char *proc_path = "/proc/";
    DIR *proc_dir = opendir(proc_path);
    if (!proc_dir)
        throw ServerInternalError(
            std::format("Failed to open directory: {}", proc_path));

    std::vector<std::string> pid_v;
    struct dirent *entry;
    while ((entry = readdir(proc_dir)) != nullptr) {
        std::string entry_name = entry->d_name;
        if (!entry_name.empty() &&
            std::all_of(entry_name.begin(), entry_name.end(), isdigit)) {
            pid_v.push_back(entry_name);
        }
    }

    closedir(proc_dir);
    return pid_v;
}

void get_proc_info(char *buf) {
    std::string result;
    auto pid_v = get_pid_vector();
    for (auto &pid : pid_v) {
        try {
            result += ProcInfo(pid).format();
        } catch (ServerInternalError) {
            continue;
        }
    }

    strcpy(buf, result.c_str());
}

void module_func(char *buf) { get_proc_info(buf); }
