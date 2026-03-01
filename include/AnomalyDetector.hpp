//
//  AnomalyDetector.hpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/28.
//

#ifndef ANOMALYDETECTOR_HPP
#define ANOMALYDETECTOR_HPP

#include <vector>
#include <unordered_map>
#include "LogEntry.hpp"
#include "IsolationForest.hpp"

class AnomalyDetector {
private:
    IsolationForest forest;
    double contamination = 0.05;
    std::vector<LogEntry> anomalies;

public:
    explicit AnomalyDetector(double contaminationFraction = 0.05);

    void train(const std::vector<LogEntry> &logs);
    std::vector<LogEntry> detect(const std::vector<LogEntry> &logs);
    
    const std::vector<LogEntry> &getAnomalies() const;
};














#endif
