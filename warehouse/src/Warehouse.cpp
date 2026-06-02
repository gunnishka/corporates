#include "Warehouse.h"
#include "FileManager.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <limits>

Warehouse& Warehouse::getInstance() {
    static Warehouse instance;
    return instance;
}

void Warehouse::loadFromFile(const std::string& filename) {
    if (FileManager::loadFromFile(filename, products)) {
        logOperation("Загружены данные из файла " + filename);
        std::cout << "Данные успешно загружены.\n";
    } else {
        std::cout << "Файл не найден. Начинаем с пустого склада.\n";
    }
}

void Warehouse::saveToFile(const std::string& filename) const {
    if (FileManager::saveToFile(filename, products)) {
    } else {
        std::cout << "Ошибка сохранения в файл!\n";
    }
}

void Warehouse::logOperation(const std::string& op) {
    logger.addRecord(op);
}

void Warehouse::addProduct(const Product& product) {
    if (findProductByCode(product.code)) {
        std::cout << "Товар с кодом " << product.code << " уже существует.\n";
        return;
    }
    products.push_back(product);
    logOperation("Добавлен товар: " + product.code + " - " + product.name);
    std::cout << "Товар добавлен.\n";
}

bool Warehouse::editProduct(const std::string& code, const std::string& newName, int newQuantity, double newPrice) {
    Product* p = findProductByCode(code);
    if (!p) {
        std::cout << "Товар не найден.\n";
        return false;
    }
    std::string oldInfo = p->code + " - " + p->name;
    p->name = newName;
    p->quantity = newQuantity;
    p->price = newPrice;
    logOperation("Изменён товар: " + oldInfo + " -> " + p->code + " - " + p->name);
    std::cout << "Товар изменён.\n";
    return true;
}

bool Warehouse::removeProduct(const std::string& code) {
    auto it = std::find_if(products.begin(), products.end(),
                           [&code](const Product& p) { return p.code == code; });
    if (it == products.end()) {
        std::cout << "Товар не найден.\n";
        return false;
    }
    logOperation("Удалён товар: " + it->code + " - " + it->name);
    products.erase(it);
    std::cout << "Товар удалён.\n";
    return true;
}

void Warehouse::showAllProducts() const {
    if (products.empty()) {
        std::cout << "Склад пуст.\n";
        return;
    }
    std::cout << "\nТЕКУЩИЕ ОСТАТКИ\n";
    std::cout << std::left << std::setw(10) << "Код"
              << std::setw(25) << "Название"
              << std::setw(10) << "Кол-во"
              << std::setw(10) << "Цена" << '\n';
    for (const auto& p : products) {
        std::cout << std::left << std::setw(10) << p.code
                  << std::setw(25) << p.name
                  << std::setw(10) << p.quantity
                  << std::setw(10) << p.price << '\n';
    }
}

bool Warehouse::incoming(const std::string& code, int amount) {
    if (amount <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return false;
    }
    Product* p = findProductByCode(code);
    if (!p) {
        std::cout << "Товар не найден.\n";
        return false;
    }
    p->quantity += amount;
    logOperation("ПРИХОД: " + code + " (" + p->name + ") +" + std::to_string(amount) +
                 " шт. Новый остаток: " + std::to_string(p->quantity));
    std::cout << "Приход оформлен. Новое количество: " << p->quantity << '\n';
    return true;
}

bool Warehouse::outgoing(const std::string& code, int amount) {
    if (amount <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return false;
    }
    Product* p = findProductByCode(code);
    if (!p) {
        std::cout << "Товар не найден.\n";
        return false;
    }
    if (p->quantity < amount) {
        std::cout << "Недостаточно товара на складе. Доступно: " << p->quantity << '\n';
        return false;
    }
    p->quantity -= amount;
    logOperation("РАСХОД: " + code + " (" + p->name + ") -" + std::to_string(amount) +
                 " шт. Новый остаток: " + std::to_string(p->quantity));
    std::cout << "Расход оформлен. Новое количество: " << p->quantity << '\n';
    return true;
}

void Warehouse::createOrder() {
    struct OrderItem {
        std::string code;
        std::string name;
        int requested;
        int available;
        double price;
    };
    std::vector<OrderItem> cart;
    double total = 0.0;

    std::cout << "\n=== ФОРМИРОВАНИЕ ЗАКАЗА ===\n";
    std::cout << "Вводите коды товаров и количество (для завершения введите 0 в коде).\n";

    while (true) {
        std::string code;
        std::cout << "Код товара (0 - закончить): ";
        std::cin >> code;
        if (code == "0") break;

        Product* p = findProductByCode(code);
        if (!p) {
            std::cout << "Товар с кодом " << code << " не найден.\n";
            continue;
        }

        int qty;
        std::cout << "Количество для " << p->name << ": ";
        std::cin >> qty;
        if (std::cin.fail() || qty <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректное количество.\n";
            continue;
        }

        if (qty > p->quantity) {
            std::cout << "Недостаточно! Доступно: " << p->quantity << "\n";
            continue;
        }

        cart.push_back({p->code, p->name, qty, p->quantity, p->price});
        total += qty * p->price;
        std::cout << "Товар добавлен в корзину.\n";
    }

    if (cart.empty()) {
        std::cout << "Корзина пуста. Заказ не сформирован.\n";
        return;
    }

    std::cout << "\n=== ВАШ ЗАКАЗ ===\n";
    std::cout << std::left << std::setw(10) << "Код"
              << std::setw(25) << "Название"
              << std::setw(10) << "Кол-во"
              << std::setw(10) << "Цена"
              << std::setw(10) << "Сумма" << '\n';
    for (const auto& item : cart) {
        double sum = item.requested * item.price;
        std::cout << std::left << std::setw(10) << item.code
                  << std::setw(25) << item.name
                  << std::setw(10) << item.requested
                  << std::setw(10) << item.price
                  << std::setw(10) << sum << '\n';
    }
    std::cout << "ИТОГО: " << total << " руб.\n";

    char confirm;
    std::cout << "Подтвердить заказ? (y/n): ";
    std::cin >> confirm;
    if (confirm == 'y' || confirm == 'Y') {
        for (const auto& item : cart) {
            Product* p = findProductByCode(item.code);
            if (p) {
                p->quantity -= item.requested;
                logOperation("ЗАКАЗ: " + item.code + " (" + item.name + ") -" +
                             std::to_string(item.requested) + " шт. (остаток стал " +
                             std::to_string(p->quantity) + ")");
            }
        }
        std::cout << "Заказ оформлен. Товары списаны со склада.\n";
    } else {
        std::cout << "Заказ отменён.\n";
    }
}

void Warehouse::searchByCode(const std::string& code) const {
    const Product* p = findProductByCode(code);
    if (!p) {
        std::cout << "Товар не найден.\n";
        return;
    }
    std::cout << "Найден товар: код=" << p->code << ", название=" << p->name
              << ", количество=" << p->quantity << ", цена=" << p->price << '\n';
}

void Warehouse::searchByName(const std::string& name) const {
    bool found = false;
    for (const auto& p : products) {
        if (p.name.find(name) != std::string::npos) {
            std::cout << "Код=" << p.code << ", название=" << p.name
                      << ", количество=" << p.quantity << ", цена=" << p.price << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "Товары не найдены.\n";
}

void Warehouse::clearForTesting() {
    products.clear();
    logger.clear();
}

size_t Warehouse::productCount() const {
    return products.size();
}

int Warehouse::getQuantity(const std::string& code) const {
    const Product* p = findProductByCode(code);
    return p ? p->quantity : -1;
}

Product* Warehouse::findProductByCode(const std::string& code) {
    auto it = std::find_if(products.begin(), products.end(),
                           [&code](const Product& p) { return p.code == code; });
    return it != products.end() ? &(*it) : nullptr;
}

const Product* Warehouse::findProductByCode(const std::string& code) const {
    auto it = std::find_if(products.begin(), products.end(),
                           [&code](const Product& p) { return p.code == code; });
    return it != products.end() ? &(*it) : nullptr;
}