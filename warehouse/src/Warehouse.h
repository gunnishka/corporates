#pragma once
#include <vector>
#include <string>
#include "Product.h"
#include "Logger.h"

class Warehouse {
public:
    static Warehouse& getInstance();

    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;

    Product* findProduct(const std::string& code);
    void addProduct(const Product& product);
    bool editProduct(const std::string& code, const std::string& newName, int newQuantity, double newPrice);
    bool removeProduct(const std::string& code);
    void showAllProducts() const;

    bool incoming(const std::string& code, int amount);
    bool outgoing(const std::string& code, int amount);
    void createOrder();

    void searchByCode(const std::string& code) const;
    void searchByName(const std::string& name) const;

    Logger& getLogger() { return logger; }

    void clearForTesting();
    size_t productCount() const;
    int getQuantity(const std::string& code) const;

private:
    Warehouse() = default;
    ~Warehouse() = default;
    Warehouse(const Warehouse&) = delete;
    Warehouse& operator=(const Warehouse&) = delete;

    Product* findProductByCode(const std::string& code);
    const Product* findProductByCode(const std::string& code) const;
    void logOperation(const std::string& op);

    std::vector<Product> products;
    Logger logger;
};