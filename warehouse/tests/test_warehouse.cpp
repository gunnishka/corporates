#include <gtest/gtest.h>
#include "Warehouse.h"

class WarehouseTest : public ::testing::Test {
protected:
    Warehouse& warehouse = Warehouse::getInstance();

    void SetUp() override {
        warehouse.clearForTesting();
    }
};

TEST_F(WarehouseTest, AddProduct) {
    Product p("T001", "Test Pizza", 5, 10.0);
    warehouse.addProduct(p);
    EXPECT_EQ(warehouse.productCount(), 1);
}

TEST_F(WarehouseTest, AddDuplicateProduct) {
    Product p("DUP", "Duplicate", 1, 1.0);
    warehouse.addProduct(p);
    warehouse.addProduct(p);
    EXPECT_EQ(warehouse.productCount(), 1);
}

TEST_F(WarehouseTest, EditExistingProduct) {
    warehouse.addProduct(Product("E1", "Old", 10, 5.0));
    EXPECT_TRUE(warehouse.editProduct("E1", "New", 20, 6.0));
    EXPECT_EQ(warehouse.getQuantity("E1"), 20);
}

TEST_F(WarehouseTest, EditNonExistingProduct) {
    EXPECT_FALSE(warehouse.editProduct("NONE", "Name", 1, 1.0));
}

TEST_F(WarehouseTest, RemoveProduct) {
    warehouse.addProduct(Product("R1", "ToRemove", 1, 1.0));
    EXPECT_TRUE(warehouse.removeProduct("R1"));
    EXPECT_EQ(warehouse.productCount(), 0);
}

TEST_F(WarehouseTest, RemoveNonExisting) {
    EXPECT_FALSE(warehouse.removeProduct("NONE"));
}

TEST_F(WarehouseTest, IncomingPositive) {
    warehouse.addProduct(Product("I1", "Item", 0, 10.0));
    EXPECT_TRUE(warehouse.incoming("I1", 5));
    EXPECT_EQ(warehouse.getQuantity("I1"), 5);
}

TEST_F(WarehouseTest, IncomingNegativeAmount) {
    warehouse.addProduct(Product("I2", "Item2", 10, 1.0));
    EXPECT_FALSE(warehouse.incoming("I2", -1));
}

TEST_F(WarehouseTest, OutgoingSufficient) {
    warehouse.addProduct(Product("O1", "Stock", 10, 1.0));
    EXPECT_TRUE(warehouse.outgoing("O1", 3));
    EXPECT_EQ(warehouse.getQuantity("O1"), 7);
}

TEST_F(WarehouseTest, OutgoingInsufficient) {
    warehouse.addProduct(Product("O2", "Low", 2, 1.0));
    EXPECT_FALSE(warehouse.outgoing("O2", 5));
}