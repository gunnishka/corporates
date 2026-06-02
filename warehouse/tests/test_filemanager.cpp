#include <gtest/gtest.h>
#include "FileManager.h"
#include "Product.h"
#include <cstdio>
#include <fstream>      // для std::ifstream, std::ofstream
#include <filesystem>   // для std::filesystem::remove

class FileManagerTest : public ::testing::Test {
protected:
    const std::string testFile = "test_warehouse.csv";

    void TearDown() override {
        std::filesystem::remove(testFile);
    }
};

TEST_F(FileManagerTest, SaveAndLoadEmpty) {
    std::vector<Product> products;
    EXPECT_TRUE(FileManager::saveToFile(testFile, products));

    std::vector<Product> loaded;
    EXPECT_TRUE(FileManager::loadFromFile(testFile, loaded));
    EXPECT_TRUE(loaded.empty());
}

TEST_F(FileManagerTest, SaveAndLoadOneProduct) {
    std::vector<Product> products = {Product("C001", "Pizza", 10, 12.5)};
    EXPECT_TRUE(FileManager::saveToFile(testFile, products));

    std::vector<Product> loaded;
    EXPECT_TRUE(FileManager::loadFromFile(testFile, loaded));
    ASSERT_EQ(loaded.size(), 1);
    EXPECT_EQ(loaded[0].code, "C001");
    EXPECT_EQ(loaded[0].name, "Pizza");
    EXPECT_EQ(loaded[0].quantity, 10);
    EXPECT_DOUBLE_EQ(loaded[0].price, 12.5);
}

TEST_F(FileManagerTest, LoadNonExistentFile) {
    std::vector<Product> loaded;
    EXPECT_FALSE(FileManager::loadFromFile("non_existent.csv", loaded));
    EXPECT_TRUE(loaded.empty());
}

TEST_F(FileManagerTest, SaveMultipleProducts) {
    std::vector<Product> products = {
        Product("A1", "Prod1", 1, 1.1),
        Product("A2", "Prod2", 2, 2.2),
        Product("A3", "Prod3", 3, 3.3)
    };
    FileManager::saveToFile(testFile, products);

    std::vector<Product> loaded;
    FileManager::loadFromFile(testFile, loaded);
    ASSERT_EQ(loaded.size(), 3);
    for (size_t i = 0; i < products.size(); ++i) {
        EXPECT_EQ(loaded[i].code, products[i].code);
        EXPECT_DOUBLE_EQ(loaded[i].price, products[i].price);
    }
}
