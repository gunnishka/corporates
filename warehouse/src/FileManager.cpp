#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool FileManager::saveToFile(const std::string& filename, const std::vector<Product>& products) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "code,name,quantity,price\n";
    for (const auto& p : products) {
        file << p.code << ','
             << p.name << ','
             << p.quantity << ','
             << p.price << '\n';
    }
    return true;
}

bool FileManager::loadFromFile(const std::string& filename, std::vector<Product>& products) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    products.clear();
    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string code, name, qtyStr, priceStr;
        if (std::getline(ss, code, ',') &&
            std::getline(ss, name, ',') &&
            std::getline(ss, qtyStr, ',') &&
            std::getline(ss, priceStr, ',')) {
            int qty = std::stoi(qtyStr);
            double price = std::stod(priceStr);
            products.emplace_back(code, name, qty, price);
        }
    }
    return true;
}