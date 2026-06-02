#pragma once
#include <string>

struct Product {
    std::string code;
    std::string name;
    int quantity = 0;
    double price = 0.0;

    Product() = default;
    Product(const std::string& c, const std::string& n, int q, double p)
        : code(c), name(n), quantity(q), price(p) {}
};