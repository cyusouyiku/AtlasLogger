//
//  StatAggregator.cpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/27.
//
// 职责是对 LogParser 提供的日志记录进行统计汇总
// 输入是vector<LogEntry>（已经解析好的日志条目）
// 输出是一些结构化的统计结果


#include <unordered_map>
#include <string>
#include <iostream>
#include <vector>
#include "StatAggregator.hpp"

using namespace std;

void StatAggregator::stat(const std::vector<LogEntry>& entries){
    
    // 清空所有计数器
    ipCount.clear();
    timeCount.clear();
    methodCount.clear();
    urlCount.clear();
    protocolCount.clear();
    statusCount.clear();
    sizeCount.clear();
    
    for(const auto &a : entries){
        ipCount[a.ip]++;
        timeCount[a.timestamp]++;
        methodCount[a.method]++;
        urlCount[a.url]++;
        protocolCount[a.protocol]++;
        statusCount[a.status]++;
        sizeCount[a.size]++;
    }
}

void StatAggregator::show() {
    std::cout << "IP Count:" << std::endl;
    for (const auto &p : ipCount) {
        std::cout << p.first << " => " << p.second << std::endl;
    }

    std::cout << "\nStatus Count:" << std::endl;
    for (const auto &p : statusCount) {
        std::cout << p.first << " => " << p.second << std::endl;
    }
}
