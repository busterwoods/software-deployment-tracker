/*
 * Software Tracker
 *
 * Unit tests for buildSheet
 * kaesti, 11/20/2026
 */

#include "buildSheet.h"
#include "softItem.h"
#include <gtest/gtest.h>
#include <utility>

TEST(buildSheetTest, DefaultConstructor)
{
    buildSheet sheet;
    EXPECT_EQ(sheet.getID(), 0);
    EXPECT_EQ(sheet.getCreatedDate(), "N/A");
    EXPECT_EQ(sheet.getCreatedTime(), "N/A");
    EXPECT_TRUE(sheet.getItems().empty());
}

TEST(buildSheetTest, SetAndGetID)
{
    buildSheet sheet;
    sheet.setID(3);
    EXPECT_EQ(sheet.getID(), 3);
}

TEST(buildSheetTest, SetAndGetCreatedDate)
{
    buildSheet sheet;
    sheet.setCreatedDate("10/31/2026");
    EXPECT_EQ(sheet.getCreatedDate(), "10/31/2026");
}

TEST(buildSheetTest, SetAndGetCreatedTime)
{
    buildSheet sheet;
    sheet.setCreatedTime("5:30 PM");
    EXPECT_EQ(sheet.getCreatedTime(), "5:30 PM");
}

TEST(buildSheetTest, AddOneItem)
{
    buildSheet sheet;
    softItem   item;
    item.setName("VS Code");
    sheet.addItem(std::move(item));

    ASSERT_EQ(sheet.getItems().size(), 1);
    EXPECT_EQ(sheet.getItems()[0].getName(), "VS Code");
}

TEST(buildSheetTest, AddMultipleItems)
{
    buildSheet sheet;
    softItem   item1;
    softItem   item2;
    item1.setName("VS Code");
    item2.setName("Firefox");
    sheet.addItem(std::move(item1));
    sheet.addItem(std::move(item2));

    ASSERT_EQ(sheet.getItems().size(), 2);
    EXPECT_EQ(sheet.getItems()[0].getName(), "VS Code");
    EXPECT_EQ(sheet.getItems()[1].getName(), "Firefox");
}
