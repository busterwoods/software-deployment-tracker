/*
 * Software Tracker
 *
 * Unit tests for buildCRUD
 * kaesti, 11/25/2026
 * dresti, 11/29/2026
 */

#include <gtest/gtest.h>

#include "buildCRUD.h"
#include "buildSheet.h"
#include "catCRUD.h"
#include "itemCRUD.h"

namespace {

// Test items and categories start with this, so leftovers can be found and removed.
const std::string prefix = "zz_test_";
const std::string testCategory = prefix + "cat";

class BuildCRUDTest : public testing::Test {
    protected:
        void SetUp() override
        {
            cleanUp();
            catCrud.insert(testCategory);
        }

        void TearDown() override { cleanUp(); }

        // Build sheets must be removed first, because they use the items, and the
        // items must be removed before the category.
        void cleanUp()
        {
            for (int id : addedSheets)
                crud.remove(id);
            addedSheets.clear();

            for (const buildSheet& sheet : crud.select())
                for (const softItem& item : sheet.getItems())
                    if (item.getName().rfind(prefix, 0) == 0)
                        crud.remove(sheet.getID());
            for (const softItem& item : itemTable.select())
                if (item.getName().rfind(prefix, 0) == 0)
                    itemTable.remove(item.getID());
            for (const category& cat : catCrud.select())
                if (cat.getName().rfind(prefix, 0) == 0)
                    catCrud.remove(cat.getID());
        }

        // Adds a build sheet and remembers it, so it is removed after the test.
        int add(const buildSheet& sheet)
        {
            int id = crud.insert(sheet);
            addedSheets.push_back(id);
            return id;
        }

        // Saves a new test item in the database and returns it.
        softItem newItem(const std::string& name)
        {
            softItem item;
            item.setName(prefix + name);
            item.setCategory(testCategory);
            return itemTable.returnItem(itemTable.insert(item));
        }

        buildCRUD        crud;
        itemCRUD         itemTable;
        catCRUD          catCrud;
        std::vector<int> addedSheets;
};

TEST_F(BuildCRUDTest, insert_addsSheet)
{
    buildSheet sheet;

    int id = add(sheet);

    EXPECT_GT(id, 0);
    EXPECT_EQ(crud.returnSheet(id).getID(), id);
}

TEST_F(BuildCRUDTest, insert_setsCreatedTime)
{
    buildSheet sheet;

    buildSheet found = crud.returnSheet(add(sheet));

    EXPECT_NE(found.getCreatedDate(), "N/A");
    EXPECT_NE(found.getCreatedTime(), "N/A");
}

TEST_F(BuildCRUDTest, insert_savesItems)
{
    buildSheet sheet;
    sheet.addItem(newItem("Firefox"));
    sheet.addItem(newItem("Chrome"));

    buildSheet found = crud.returnSheet(add(sheet));

    ASSERT_EQ(found.getItems().size(), 2u);
    EXPECT_EQ(found.getItems()[0].getName(), prefix + "Firefox");
    EXPECT_EQ(found.getItems()[1].getName(), prefix + "Chrome");
}

TEST_F(BuildCRUDTest, insert_rejectsUnknownItem)
{
    buildSheet sheet;
    sheet.addItem(softItem());

    EXPECT_EQ(crud.insert(sheet), -1);
}

TEST_F(BuildCRUDTest, select_includesSheet)
{
    buildSheet sheet;
    sheet.addItem(newItem("Firefox"));
    int id = add(sheet);

    bool found = false;
    for (const buildSheet& other : crud.select())
        if (other.getID() == id)
            found = true;

    EXPECT_TRUE(found);
}

TEST_F(BuildCRUDTest, update_replacesItems)
{
    buildSheet sheet;
    sheet.addItem(newItem("Firefox"));
    int id = add(sheet);

    buildSheet changed;
    changed.setID(id);
    changed.addItem(newItem("Chrome"));

    EXPECT_EQ(crud.update(changed), 1);

    buildSheet found = crud.returnSheet(id);
    ASSERT_EQ(found.getItems().size(), 1u);
    EXPECT_EQ(found.getItems()[0].getName(), prefix + "Chrome");
}

TEST_F(BuildCRUDTest, update_missingSheetChangesNothing)
{
    buildSheet sheet;
    sheet.setID(2000000000);

    EXPECT_EQ(crud.update(sheet), 0);
}

TEST_F(BuildCRUDTest, remove_removesSheetButKeepsItems)
{
    softItem   item = newItem("Firefox");
    int        itemId = item.getID();
    buildSheet sheet;
    sheet.addItem(std::move(item));
    int id = add(sheet);

    EXPECT_EQ(crud.remove(id), 1);
    EXPECT_EQ(crud.returnSheet(id).getID(), 0);
    EXPECT_EQ(itemTable.returnItem(itemId).getID(), itemId);
}

TEST_F(BuildCRUDTest, remove_missingIdRemovesNothing)
{
    EXPECT_EQ(crud.remove(2000000000), 0);
}

} // namespace
