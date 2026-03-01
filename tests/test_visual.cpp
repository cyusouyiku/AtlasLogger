#include "../include/LogParser.hpp"
#include "../include/visual.hpp"
#include <vector>
#include <iostream>

int main() {
    LogParser parser("data/sample_logs/access.log");
    parser.parse();
    const auto& entries = parser.getEntries();

    Visual visualizer;
    visualizer.visual(entries);

    std::cout << "result.json 已生成！" << std::endl;
    return 0;
}
