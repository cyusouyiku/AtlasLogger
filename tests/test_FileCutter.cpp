#include "FileCutter.hpp"
#include <iostream>

int main() {
    // 切割 access.log 到 data/sample_logs 目录下
    FileCutter cutter("data/sample_logs/access.log");
    cutter.split();
    std::cout << "文件切割完成！" << std::endl;
    return 0;
}
