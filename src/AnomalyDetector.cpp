//
//  AnomalyDetector.cpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/28.
//

#include "AnomalyDetector.hpp"

#include <algorithm>
#include <cmath>

AnomalyDetector::AnomalyDetector(double contaminationFraction)
    : forest(100, contaminationFraction, 256), contamination(contaminationFraction) {}

void AnomalyDetector::train(const std::vector<LogEntry> &logs) {
    forest.train(logs);
}

std::vector<LogEntry> AnomalyDetector::detect(const std::vector<LogEntry> &logs) {
    anomalies = forest.detect(logs);
    return anomalies;
}

const std::vector<LogEntry> &AnomalyDetector::getAnomalies() const {
    return anomalies;
}

