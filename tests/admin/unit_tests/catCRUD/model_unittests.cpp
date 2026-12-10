/*
 * catCRUD model unit tests
 * 11/17/2026, dresti
 */
#include <gtest/gtest.h>

#include "catCRUD.h"

namespace {

// Test categories start with this, so leftovers can be found and removed.
const std::string prefix = "zz_test_";

class CatCRUDTest : public testing::Test {
    protected:
        void SetUp() override { removeTestCategories(); }
        void TearDown() override { removeTestCategories(); }

        void removeTestCategories()
        {
            for (const category& cat : crud.select())
                if (cat.getName().rfind(prefix, 0) == 0)
                    crud.remove(cat.getID());
        }

        catCRUD crud;
};

TEST_F(CatCRUDTest, insert_addsCategory)
{
    int id = crud.insert(prefix + "CS");

    EXPECT_GE(id, 0);
    EXPECT_EQ(crud.returnCat(id).getName(), prefix + "CS");
}

TEST_F(CatCRUDTest, insert_rejectsEmptyName)
{
    EXPECT_EQ(crud.insert(""), -1);
}

TEST_F(CatCRUDTest, update_changesName)
{
    int id = crud.insert(prefix + "CS");

    EXPECT_EQ(crud.update(id, prefix + "CIS"), 1);
    EXPECT_EQ(crud.returnCat(id).getName(), prefix + "CIS");
}

TEST_F(CatCRUDTest, remove_removesCategory)
{
    int id = crud.insert(prefix + "CS");

    EXPECT_EQ(crud.remove(id), 1);
    EXPECT_EQ(crud.returnCat(id).getID(), -1);
}

TEST_F(CatCRUDTest, remove_missingIdRemovesNothing)
{
    EXPECT_EQ(crud.remove(2000000000), 0);
}

} // namespace
