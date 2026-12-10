/*
 * userCRUD model unit tests
 * 11/22/2026, dresti
 */
#include <gtest/gtest.h>

#include "userCRUD.h"

namespace {

// Test users start with this, so leftovers can be found and removed.
const std::string prefix = "zz_test_";

class UserCRUDTest : public testing::Test {
    protected:
        void SetUp() override { removeTestUsers(); }
        void TearDown() override { removeTestUsers(); }

        void removeTestUsers()
        {
            for (editableUser& user : crud.select())
                if (user.getUsername().rfind(prefix, 0) == 0)
                    crud.remove(user.getID());
        }

        userCRUD crud;
};

TEST_F(UserCRUDTest, insert_addsUser)
{
    int id = crud.insert("builder", prefix + "kade", "pw");

    EXPECT_GE(id, 0);
    EXPECT_EQ(crud.returnUser(id).getUsername(), prefix + "kade");
}

TEST_F(UserCRUDTest, insert_rejectsEmptyUsername)
{
    EXPECT_EQ(crud.insert("builder", "", "pw"), -1);
}

TEST_F(UserCRUDTest, insert_rejectsUnknownType)
{
    EXPECT_EQ(crud.insert("boss", prefix + "kade", "pw"), -1);
}

TEST_F(UserCRUDTest, update_changesType)
{
    int id = crud.insert("viewer", prefix + "kade", "pw");

    EXPECT_EQ(crud.update("builder", prefix + "kade", "pw"), 1);
    EXPECT_EQ(crud.returnUser(id).getType(), "builder");
}

TEST_F(UserCRUDTest, remove_removesUser)
{
    int id = crud.insert("builder", prefix + "kade", "pw");

    EXPECT_EQ(crud.remove(id), 1);
    EXPECT_EQ(crud.returnUser(id).getID(), -1);
}

TEST_F(UserCRUDTest, remove_missingIdRemovesNothing)
{
    EXPECT_EQ(crud.remove(2000000000), 0);
}

} // namespace
