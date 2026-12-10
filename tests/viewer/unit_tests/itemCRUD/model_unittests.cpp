/*
 * itemCRUD model unit tests
 * 11/19/2026, dresti
 */
#include <gtest/gtest.h>

#include "catCRUD.h"
#include "itemCRUD.h"

namespace {

// Test items and categories start with this, so leftovers can be found and removed.
const std::string prefix = "zz_test_";
const std::string testCategory = prefix + "cat";

class ItemCRUDTest : public testing::Test {
    protected:
        void SetUp() override
        {
            cleanUp();
            catCrud.insert(testCategory);
        }

        void TearDown() override { cleanUp(); }

        // Items must be removed first, because they use the category.
        void cleanUp()
        {
            for (const softItem& item : crud.select())
                if (item.getName().rfind(prefix, 0) == 0)
                    crud.remove(item.getID());
            for (const category& cat : catCrud.select())
                if (cat.getName().rfind(prefix, 0) == 0)
                    catCrud.remove(cat.getID());
        }

        // Gives an item a test name and the test category.
        void fill(softItem& item, const std::string& name)
        {
            item.setName(prefix + name);
            item.setCategory(testCategory);
        }

        itemCRUD crud;
        catCRUD  catCrud;
};

TEST_F(ItemCRUDTest, insert_addsItem)
{
    softItem item;
    fill(item, "Firefox");

    int id = crud.insert(item);

    EXPECT_GE(id, 0);
    EXPECT_EQ(crud.returnItem(id).getName(), prefix + "Firefox");
}

TEST_F(ItemCRUDTest, insert_savesDetails)
{
    softItem item;
    fill(item, "Firefox");
    item.setVersion(3);
    item.setURL("https://example.com");
    item.setLicense("MPL");
    item.setStatus(true);
    item.addNote("first");
    item.addNote("second");

    softItem found = crud.returnItem(crud.insert(item));

    EXPECT_EQ(found.getVersion(), 3);
    EXPECT_EQ(found.getURL(), "https://example.com");
    EXPECT_EQ(found.getLicense(), "MPL");
    EXPECT_EQ(found.getCategory(), testCategory);
    EXPECT_TRUE(found.isActive());
    EXPECT_EQ(found.getFirstNote(), "first");
    EXPECT_EQ(found.getLastNote(), "second");
}

TEST_F(ItemCRUDTest, insert_rejectsEmptyName)
{
    softItem item;
    fill(item, "Firefox");
    item.setName("");

    EXPECT_EQ(crud.insert(item), -1);
}

TEST_F(ItemCRUDTest, insert_rejectsUnknownCategory)
{
    softItem item;
    fill(item, "Firefox");
    item.setCategory(prefix + "nope");

    EXPECT_EQ(crud.insert(item), -1);
}

TEST_F(ItemCRUDTest, selectSorted_sortsByName)
{
    softItem b;
    softItem a;
    fill(b, "Bravo");
    fill(a, "Alpha");
    crud.insert(b);
    crud.insert(a);

    // Other items may be in the database, so only look at the test items.
    std::vector<std::string> names;
    for (const softItem& item : crud.selectSorted("name"))
        if (item.getName().rfind(prefix, 0) == 0)
            names.push_back(item.getName());

    ASSERT_EQ(names.size(), 2u);
    EXPECT_EQ(names[0], prefix + "Alpha");
    EXPECT_EQ(names[1], prefix + "Bravo");
}

TEST_F(ItemCRUDTest, update_changesName)
{
    softItem item;
    fill(item, "Firefox");
    int id = crud.insert(item);

    item.setID(id);
    item.setName(prefix + "Chrome");

    EXPECT_EQ(crud.update(item), 1);
    EXPECT_EQ(crud.returnItem(id).getName(), prefix + "Chrome");
}

TEST_F(ItemCRUDTest, remove_removesItem)
{
    softItem item;
    fill(item, "Firefox");
    int id = crud.insert(item);

    EXPECT_EQ(crud.remove(id), 1);
    EXPECT_EQ(crud.returnItem(id).getID(), 0);
}

TEST_F(ItemCRUDTest, remove_missingIdRemovesNothing)
{
    EXPECT_EQ(crud.remove(2000000000), 0);
}

} // namespace
