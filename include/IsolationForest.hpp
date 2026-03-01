//
//  IsolationForest.hpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/28.
//

#ifndef ISOLATION_FOREST_HPP
#define ISOLATION_FOREST_HPP

#include <vector>
#include <string>
#include "LogEntry.hpp"

class IsolationForest {
public:
    explicit IsolationForest(int numTrees = 100, double contaminationFraction = 0.05, int subSampleSize = 256);

    void train(const std::vector<LogEntry> &logs);
    std::vector<LogEntry> detect(const std::vector<LogEntry> &logs);
    const std::vector<LogEntry> &getAnomalies() const;
    void setParameters(int numTrees, double contaminationFraction, int subSampleSize = 256);

private:
    int nTrees = 100;
    double contamination = 0.05;
    int psi = 256; // subsample size per tree
    std::vector<LogEntry> trainingLogs;
    std::vector<LogEntry> anomalies;
};













#endif
