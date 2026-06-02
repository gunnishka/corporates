#pragma once
#include <vector>
#include <string>

class Logger {
public:
    void addRecord(const std::string& operation);
    void showRecords() const;
    const std::vector<std::string>& getRecords() const { return records; }
    void clear();

private:
    std::vector<std::string> records;
};