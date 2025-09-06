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
        throw ServerInternalError("Failed to open file: " + status_path);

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
}

ProcInfo::ProcInfo(const std::string &_pid)
    : pid(_pid), uid(0), gid(0), user(), group(), program(), rss() {
    read_status_file();
    get_user_by_uid();
    get_grp_by_gid();
}

std::string ProcInfo::format() const {
    return std::format("Process Infomation:\n"
                       "Program Name:\t{}\n"
                       "Pid:\t{}\n"
                       "Uid:\t{}\n"
                       "User:\t{}\n"
                       "Gid:\t{}\n"
                       "Group:\t{}\n"
                       "VmRSS:\t{} KB\n",
                       program, pid, uid, user, gid, group, rss);
}
