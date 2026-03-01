//
//  LogParser.hpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/26.
//

#ifndef LOGPARSER_HPP
#define LOGPARSER_HPP

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include "LogEntry.hpp"


class LogParser {
    std::string filepath;
    std::vector<LogEntry> entries;

public:
    LogParser(const std::string& path) : filepath(path) {}

    void parseLine(const std::string& line);
    void parse();
    const std::vector<LogEntry>& getEntries() const { return entries; }
};

#endif // !LOGPARSER_HPP
