#include "Logger.h"
#include <iostream>
#include <iomanip>

void Logger::addRecord(const std::string& operation) {
    records.push_back(operation);
}

void Logger::showRecords() const {
    if (records.empty()) {
        std::cout << "Журнал операций пуст\n";
        return;
    }
    std::cout << "\nЖУРНАЛ ОПЕРАЦИЙ\n";
    for (size_t i = 0; i < records.size(); ++i) {
        std::cout << i + 1 << ". " << records[i] << '\n';
    }
}

void Logger::clear() {
    records.clear();
}