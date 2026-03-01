//
//  StatAggergator.hpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/27.
//

// 职责是对 LogParser 提供的日志记录进行统计汇总
// 输入是vector<LogEntry>（已经解析好的日志条目）
// 输出是一些结构化的统计结果

#ifndef STATAGGREGATOR_HPP
#define STATAGGREGATOR_HPP

#include <vector>
#include <string>
#include <unordered_map>
#include "LogEntry.hpp"

class StatAggregator {
    std::string filepath;
    std::vector<LogEntry> entries;
    std::unordered_map<std::string, int> ipCount;
    std::unordered_map<std::string, int> timeCount;
    std::unordered_map<std::string, int> methodCount;
    std::unordered_map<std::string, int> urlCount;
    std::unordered_map<std::string, int> protocolCount;
    std::unordered_map<int, int> statusCount;
    std::unordered_map<int, int> sizeCount;


public:
    StatAggregator(const std::string& path) : filepath(path) {}

    void stat(const std::vector<LogEntry>& entries);
    void show();
};
















#endif // STATAGGREGATOR_HPP
