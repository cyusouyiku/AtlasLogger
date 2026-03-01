//
//  IsolationForest.cpp
//  高性能日志数据分析与可视化系统
//
//  Created by 张宗煜 on 2025/9/29.
//

#include "IsolationForest.hpp"

#include <algorithm>
#include <random>
#include <cmath>

namespace {
struct INode {
    bool isLeaf;
    int feature; // 0: status, 1: size
    double split;
    INode* left;
    INode* right;
    int size;
    INode(): isLeaf(true), feature(0), split(0.0), left(nullptr), right(nullptr), size(0) {}
};

double avgPathLength(int n) {
    if (n <= 1) return 0.0;
    return 2.0 * (std::log(n - 1.0) + 0.5772156649) - 2.0 * (static_cast<double>(n - 1) / n);
}

double pathLength(const LogEntry &e, const INode* node, int current) {
    if (!node) return current;
    if (node->isLeaf || (!node->left && !node->right)) return current + avgPathLength(node->size);
    double value = (node->feature == 0) ? static_cast<double>(e.status) : static_cast<double>(e.size);
    if (value < node->split) return pathLength(e, node->left, current + 1);
    return pathLength(e, node->right, current + 1);
}

void freeTree(INode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}
}

class ForestImpl {
public:
    std::vector<INode*> trees;
    ~ForestImpl() { for (auto *t : trees) freeTree(t); }
};

IsolationForest::IsolationForest(int numTrees, double contaminationFraction, int subSampleSize)
    : nTrees(numTrees), contamination(contaminationFraction), psi(subSampleSize) {}

void IsolationForest::setParameters(int numTrees, double contaminationFraction, int subSampleSize) {
    nTrees = numTrees;
    contamination = contaminationFraction;
    psi = subSampleSize;
}

static INode* buildTree(const std::vector<LogEntry> &sample, int height, int heightLimit, std::mt19937 &rng) {
    INode *node = new INode();
    node->size = static_cast<int>(sample.size());
    if (height >= heightLimit || sample.size() <= 1) {
        node->isLeaf = true;
        return node;
    }
    // choose feature
    std::uniform_int_distribution<int> featureDist(0, 1);
    int feature = featureDist(rng);
    double minV = std::numeric_limits<double>::infinity();
    double maxV = -std::numeric_limits<double>::infinity();
    for (const auto &e : sample) {
        double v = (feature == 0) ? static_cast<double>(e.status) : static_cast<double>(e.size);
        if (v < minV) minV = v;
        if (v > maxV) maxV = v;
    }
    if (!(maxV > minV)) {
        node->isLeaf = true;
        return node;
    }
    std::uniform_real_distribution<double> splitDist(minV, maxV);
    double split = splitDist(rng);
    std::vector<LogEntry> leftSet; leftSet.reserve(sample.size());
    std::vector<LogEntry> rightSet; rightSet.reserve(sample.size());
    for (const auto &e : sample) {
        double v = (feature == 0) ? static_cast<double>(e.status) : static_cast<double>(e.size);
        if (v < split) leftSet.push_back(e); else rightSet.push_back(e);
    }
    node->isLeaf = false;
    node->feature = feature;
    node->split = split;
    node->left = buildTree(leftSet, height + 1, heightLimit, rng);
    node->right = buildTree(rightSet, height + 1, heightLimit, rng);
    return node;
}

void IsolationForest::train(const std::vector<LogEntry> &logs) {
    trainingLogs = logs;
}

std::vector<LogEntry> IsolationForest::detect(const std::vector<LogEntry> &logs) {
    const std::vector<LogEntry> &data = trainingLogs.empty() ? logs : trainingLogs;
    int n = static_cast<int>(data.size());
    if (n == 0) { anomalies.clear(); return anomalies; }

    int subSize = std::min(psi, n);
    int heightLimit = static_cast<int>(std::ceil(std::log2(subSize))) + 1;

    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> idxDist(0, n - 1);

    ForestImpl forest;
    forest.trees.reserve(nTrees);
    for (int t = 0; t < nTrees; ++t) {
        std::vector<LogEntry> sample; sample.reserve(subSize);
        for (int i = 0; i < subSize; ++i) sample.push_back(data[idxDist(rng)]);
        forest.trees.push_back(buildTree(sample, 0, heightLimit, rng));
    }

    std::vector<std::pair<double, size_t>> scores; scores.reserve(logs.size());
    double c = avgPathLength(subSize);
    for (size_t i = 0; i < logs.size(); ++i) {
        double pathSum = 0.0;
        for (auto *tree : forest.trees) pathSum += pathLength(logs[i], tree, 0);
        double Eh = pathSum / static_cast<double>(forest.trees.size());
        double score = std::pow(2.0, -Eh / c); // anomaly score in [0,1]
        scores.emplace_back(score, i);
    }

    std::sort(scores.begin(), scores.end(), [](const auto &a, const auto &b){ return a.first > b.first; });
    size_t k = static_cast<size_t>(std::ceil(contamination * static_cast<double>(scores.size())));
    if (k == 0 && !scores.empty()) k = 1;

    anomalies.clear();
    for (size_t i = 0; i < scores.size() && i < k; ++i) anomalies.push_back(logs[scores[i].second]);
    return anomalies;
}

const std::vector<LogEntry> &IsolationForest::getAnomalies() const {
    return anomalies;
}


