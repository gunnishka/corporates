#include <gtest/gtest.h>
#include "Logger.h"

TEST(LoggerTest, InitiallyEmpty) {
    Logger logger;
    EXPECT_TRUE(logger.getRecords().empty());
}

TEST(LoggerTest, AddSingleRecord) {
    Logger logger;
    logger.addRecord("Тестовая операция");
    auto records = logger.getRecords();
    ASSERT_EQ(records.size(), 1);
    EXPECT_EQ(records[0], "Тестовая операция");
}

TEST(LoggerTest, AddMultipleRecords) {
    Logger logger;
    logger.addRecord("Первая");
    logger.addRecord("Вторая");
    auto records = logger.getRecords();
    ASSERT_EQ(records.size(), 2);
    EXPECT_EQ(records[0], "Первая");
    EXPECT_EQ(records[1], "Вторая");
}

TEST(LoggerTest, ClearRecords) {
    Logger logger;
    logger.addRecord("Запись");
    logger.clear();
    EXPECT_TRUE(logger.getRecords().empty());
}

TEST(LoggerTest, ShowRecordsDoesNotCrashWhenEmpty) {
    Logger logger;
    EXPECT_NO_THROW(logger.showRecords());
}

TEST(LoggerTest, ShowRecordsWithData) {
    Logger logger;
    logger.addRecord("Тест");
    EXPECT_NO_THROW(logger.showRecords());
}

TEST(LoggerTest, AddEmptyString) {
    Logger logger;
    logger.addRecord("");
    auto records = logger.getRecords();
    ASSERT_EQ(records.size(), 1);
    EXPECT_EQ(records[0], "");
}