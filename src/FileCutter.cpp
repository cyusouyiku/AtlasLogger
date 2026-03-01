#include "FileCutter.hpp"

FileCutter::FileCutter(const std::string& path) : filepath(path) {}
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "FileCutter.hpp"

void FileCutter::split() {
    std::ifstream file(filepath);
    if (!file.is_open()) return;

    results.clear();
    chunks.clear();
    std::string line;

    // 读取所有行
    while (std::getline(file, line)) {
        results.push_back(line);
    }
    file.close();

    int n = results.size();
    int baseSize = n / 8;
    int remainder = n % 8;
    int start = 0;

    // 兼容性处理：用字符串分割路径
    std::string dir, base;
    size_t lastSlash = filepath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        dir = filepath.substr(0, lastSlash + 1);
        base = filepath.substr(lastSlash + 1);
    } else {
        dir = "";
        base = filepath;
    }
    for (int i = 0; i < 8; i++) {
        int currentSize = baseSize + (i < remainder ? 1 : 0);
        std::vector<std::string> chunk(results.begin() + start, results.begin() + start + currentSize);
        chunks.push_back(chunk);
        start += currentSize;

    // 输出到原始文件同目录
    std::string outFilename = dir + base + "_part" + std::to_string(i + 1) + ".txt";
    std::ofstream outFile(outFilename);
        for (const auto& l : chunk) {
            outFile << l << "\n";
        }
        outFile.close();
    }
}
