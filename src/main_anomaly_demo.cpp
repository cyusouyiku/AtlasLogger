#include "../include/AnomalyDetector.hpp"
#include "../include/IsolationForest.hpp"
#include "../include/LogParser.hpp"
#include "../include/nlohmann/json.hpp"
#include <iostream>
#include <vector>
#include <fstream>

int main() {
    // 从构建产物所在目录运行（build/bin），数据目录位于上一级: ../data
    LogParser parser("../data/sample_logs/access.log");
    parser.parse();
    const auto& entries = parser.getEntries();
    
    std::cout << "解析了 " << entries.size() << " 条日志记录" << std::endl;
    
    // 创建异常检测器
    AnomalyDetector detector;
    
    // 检测异常
    detector.train(entries);
    auto anomalies = detector.detect(entries);
    
    std::cout << "检测到 " << anomalies.size() << " 个异常" << std::endl;

    // 输出 JSON 结果到 ../data/result.json
    nlohmann::json j;
    j["total"] = entries.size();
    j["anomaly_count"] = anomalies.size();
    j["anomalies"] = nlohmann::json::array();
    for (const auto &e : anomalies) {
        j["anomalies"].push_back({
            {"ip", e.ip},
            {"timestamp", e.timestamp},
            {"method", e.method},
            {"url", e.url},
            {"protocol", e.protocol},
            {"status", e.status},
            {"size", e.size}
        });
    }

    std::ofstream fout("../data/result.json");
    if (fout) {
        fout << j.dump(2);
        std::cout << "结果已写入 ../data/result.json" << std::endl;
    } else {
        std::cerr << "无法写入 ../data/result.json" << std::endl;
    }

    return 0;
}

