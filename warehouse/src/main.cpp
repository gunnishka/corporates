#include "Warehouse.h"
#include "Logger.h"
#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN "cls"
#else
    #define CLEAR_SCREEN "clear"
#endif

void clearScreen() {
    system(CLEAR_SCREEN);
}

void waitEnter() {
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    system("chcp 65001 > nul");
#endif

    std::ios::sync_with_stdio(false);

    Warehouse& warehouse = Warehouse::getInstance();
    const std::string dataFile = "warehouse.csv";

    warehouse.loadFromFile(dataFile);

    int choice = -1;
    while (choice != 0) {
        clearScreen();

        std::cout << "   СИСТЕМА УПРАВЛЕНИЯ СКЛАДОМ\n";
        std::cout << "1. Добавить товар\n";
        std::cout << "2. Редактировать товар\n";
        std::cout << "3. Удалить товар\n";
        std::cout << "4. Приход товара\n";
        std::cout << "5. Расход товара\n";
        std::cout << "6. Показать все товары (остатки)\n";
        std::cout << "7. Сформировать заказ\n";
        std::cout << "8. Поиск товара\n";
        std::cout << "9. Журнал операций\n";
        std::cout << "0. Выход (с сохранением)\n";
        std::cout << "Ваш выбор: ";
        std::cout.flush();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода. Введите число от 0 до 9.\n";
            waitEnter();
            continue;
        }

        switch (choice) {
            case 1: {
                std::string code, name;
                int qty;
                double price;
                std::cout << "Код товара: "; std::cin >> code;
                std::cout << "Название: "; std::cin.ignore(); std::getline(std::cin, name);
                std::cout << "Количество: "; std::cin >> qty;
                std::cout << "Цена: "; std::cin >> price;
                if (std::cin.fail() || qty < 0 || price < 0) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Некорректные данные.\n";
                } else {
                    warehouse.addProduct(Product(code, name, qty, price));
                }
                break;
            }
            case 2: {
                std::string code;
                std::cout << "Код редактируемого товара: "; std::cin >> code;
                std::string newName;
                int newQty;
                double newPrice;
                std::cout << "Новое название: "; std::cin.ignore(); std::getline(std::cin, newName);
                std::cout << "Новое количество: "; std::cin >> newQty;
                std::cout << "Новая цена: "; std::cin >> newPrice;
                warehouse.editProduct(code, newName, newQty, newPrice);
                break;
            }
            case 3: {
                std::string code;
                std::cout << "Код удаляемого товара: "; std::cin >> code;
                warehouse.removeProduct(code);
                break;
            }
            case 4: {
                std::string code;
                int amount;
                std::cout << "Код товара: "; std::cin >> code;
                std::cout << "Количество прихода: "; std::cin >> amount;
                warehouse.incoming(code, amount);
                break;
            }
            case 5: {
                std::string code;
                int amount;
                std::cout << "Код товара: "; std::cin >> code;
                std::cout << "Количество расхода: "; std::cin >> amount;
                warehouse.outgoing(code, amount);
                break;
            }
            case 6:
                warehouse.showAllProducts();
                break;
            case 7:
                warehouse.createOrder();
                break;
            case 8: {
                int searchChoice;
                std::cout << "Поиск по: 1 - коду, 2 - названию: ";
                std::cin >> searchChoice;
                if (searchChoice == 1) {
                    std::string code;
                    std::cout << "Код: "; std::cin >> code;
                    warehouse.searchByCode(code);
                } else if (searchChoice == 2) {
                    std::string name;
                    std::cout << "Название (или часть): "; std::cin.ignore(); std::getline(std::cin, name);
                    warehouse.searchByName(name);
                } else {
                    std::cout << "Неверный выбор.\n";
                }
                break;
            }
            case 9:
                warehouse.getLogger().showRecords();
                break;
            case 0:
                std::cout << "Сохранение данных...\n";
                warehouse.saveToFile(dataFile);
                std::cout << "До свидания!\n";
                break;
            default:
                std::cout << "Неверный пункт меню.\n";
        }

        if (choice != 0) {
            warehouse.saveToFile(dataFile);
            waitEnter();
        }
    }
    return 0;
}