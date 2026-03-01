//
//  LogEntry.hpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/28.
//


#ifndef LOGENTRY_HPP
#define LOGENTRY_HPP

#include <string>

struct LogEntry {
    std::string ip;
    std::string timestamp;
    std::string method;
    std::string url;
    std::string protocol;
    int status;
    int size;
};

#endif // !LOGENTRY_HPP
