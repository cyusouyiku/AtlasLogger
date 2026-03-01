#ifndef FILECUTTER_HPP
#define FILECUTTER_HPP

#include <string>
#include <vector>

class FileCutter {
public:
    explicit FileCutter(const std::string& path);
    void split();

private:
    std::string filepath;
    std::vector<std::string> results;
    std::vector<std::vector<std::string>> chunks;
};

#endif // FILECUTTER_HPP
