#include <gtest/gtest.h>
#include "Warehouse.h"
#include <fstream>
#include <filesystem>

class ScenariosTest : public ::testing::Test {
protected:
    Warehouse& wh = Warehouse::getInstance();
    const std::string testFile = "scenario_test.csv";

    void SetUp() override {
        wh.clearForTesting();
        std::filesystem::remove(testFile);
    }
    void TearDown() override {
        std::filesystem::remove(testFile);
    }
};

TEST_F(ScenariosTest, full_cycle) {
    wh.addProduct(Product("L1", "Lifecycle", 10, 100.0));
    EXPECT_EQ(wh.productCount(), 1);
    wh.editProduct("L1", "Lifecycle Edited", 20, 150.0);
    wh.incoming("L1", 5);
    wh.outgoing("L1", 10);
    wh.removeProduct("L1");
    EXPECT_EQ(wh.productCount(), 0);
}

TEST_F(ScenariosTest, incoming_outgoing) {
    wh.addProduct(Product("IO1", "Test", 5, 10.0));
    EXPECT_TRUE(wh.incoming("IO1", 3));
    EXPECT_TRUE(wh.outgoing("IO1", 4));
    EXPECT_FALSE(wh.outgoing("IO1", 10));
}

TEST_F(ScenariosTest, order_check) {
    wh.addProduct(Product("ORD", "Pizza", 2, 100.0));
    EXPECT_TRUE(wh.outgoing("ORD", 2));
    EXPECT_FALSE(wh.outgoing("ORD", 1));
}

TEST_F(ScenariosTest, save_load) {
    wh.addProduct(Product("SL1", "SaveLoad", 7, 8.5));
    wh.saveToFile(testFile);
    wh.clearForTesting();
    wh.loadFromFile(testFile);
    EXPECT_EQ(wh.productCount(), 1);
}

TEST_F(ScenariosTest, search) {
    wh.addProduct(Product("S1", "Margherita", 1, 1.0));
    testing::internal::CaptureStdout();
    wh.searchByName("Margherita");
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("S1"), std::string::npos);
}