#pragma once
#include <string>
#include <vector>
#include "Product.h"

class FileManager {
public:
    static bool saveToFile(const std::string& filename, const std::vector<Product>& products);
    static bool loadFromFile(const std::string& filename, std::vector<Product>& products);
};