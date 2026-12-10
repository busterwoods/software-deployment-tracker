/*
 * PC Software Deployment Tracker
 *
 * Unit tests for manageUsers
 * dresti, 12/01/2026
 */
#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <gtest/gtest.h>

#include "manageUsers.h"
#include "user.h"
#include "userCRUD.h"

namespace {

// The test user has this name, so a leftover one can be found and removed.
const std::string testName = "zz_test_page_user";

void
removeTestUser(userCRUD& crud)
{
    for (editableUser& person : crud.select())
        if (person.getUsername() == testName)
            crud.remove(person.getID());
}

TEST(ManageUsersTest, DefaultConstructor)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);

    EXPECT_NO_THROW({ manageUsers page; });
}

TEST(ManageUsersTest, ConstructorWithUser)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);
    userCRUD                   crud;

    removeTestUser(crud);
    crud.insert("viewer", testName, "testpassword");

    EXPECT_NO_THROW({ manageUsers page; });

    removeTestUser(crud);
}

} // namespace
