#include <gtest/gtest.h>
#include "Product.h"

TEST(ProductTest, DefaultConstructor) {
    Product p;
    EXPECT_EQ(p.code, "");
    EXPECT_EQ(p.name, "");
    EXPECT_EQ(p.quantity, 0);
    EXPECT_EQ(p.price, 0.0);
}

TEST(ProductTest, ParameterizedConstructor) {
    Product p("A001", "Телефон", 10, 15000.5);
    EXPECT_EQ(p.code, "A001");
    EXPECT_EQ(p.name, "Телефон");
    EXPECT_EQ(p.quantity, 10);
    EXPECT_DOUBLE_EQ(p.price, 15000.5);
}

TEST(ProductTest, EmptyCode) {
    Product p("", "Ноутбук", 5, 50000);
    EXPECT_EQ(p.code, "");
}

TEST(ProductTest, NegativeQuantity) {
    Product p("B002", "Мышь", -3, 1200);
    EXPECT_EQ(p.quantity, -3);
}

TEST(ProductTest, NegativePrice) {
    Product p("C003", "Клавиатура", 7, -500);
    EXPECT_DOUBLE_EQ(p.price, -500);
}

TEST(ProductTest, VeryLongName) {
    std::string longName(1000, 'A');
    Product p("D004", longName, 1, 100);
    EXPECT_EQ(p.name.size(), 1000);
}

TEST(ProductTest, ZeroQuantityAndPrice) {
    Product p("E005", "Тестовый", 0, 0.0);
    EXPECT_EQ(p.quantity, 0);
    EXPECT_DOUBLE_EQ(p.price, 0.0);
}