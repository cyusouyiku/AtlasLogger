//
//  LogParser.cpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/26.
//

//指责就是把原始的日志文件转成统一的数据格式，方便后续的使用

// Nginx数据模版：$remote_addr - $remote_user [$time_local] "$request" $status $body_bytes_sent
//实际例子：192.168.1.10 - - [26/Sep/2025:12:35:01 +0800] "POST /api/login HTTP/1.1" 302 512 "-" "curl/7.68.0"

#include "LogParser.hpp"
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
using namespace std;

void LogParser::parseLine(const string& line) {
        LogEntry entry;
        size_t pos = 0, next;

        // 1. IP
        next = line.find(' ');
        entry.ip = line.substr(0, next);
        pos = next + 1;

        // 跳过 " - - "
        pos = line.find("[", pos);
        if (pos == string::npos) return;
        size_t end = line.find("]", pos);
        if (end == string::npos) return;

        // 2. timestamp
        entry.timestamp = line.substr(pos + 1, end - pos - 1);
        pos = end + 2; // 跳过 "] "

        // 3. method, url, protocol
        if (line[pos] == '"') pos++;
        next = line.find('"', pos);
        string request = line.substr(pos, next - pos);
        pos = next + 2; // 跳过 '" '

        stringstream ss(request);
        ss >> entry.method >> entry.url >> entry.protocol;

        // 4. status
        next = line.find(' ', pos);
        entry.status = stoi(line.substr(pos, next - pos));
        pos = next + 1;

        // 5. size
        string sizeStr = line.substr(pos);
        entry.size = (sizeStr == "-") ? 0 : stoi(sizeStr);

        entries.push_back(entry);
}

void LogParser::parse(){
        ifstream fin(filepath);
        if (!fin) {
            cerr << "Cannot open file: " << filepath << endl;
            return;
        }
        string line;
        while(getline(fin,line)){
            parseLine(line);
        }
        
    }


