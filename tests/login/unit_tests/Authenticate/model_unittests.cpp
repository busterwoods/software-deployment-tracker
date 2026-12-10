/*
 * authenticate model unit tests
 * 11/23/2026, dresti
 */
#include <gtest/gtest.h>

#include "authenticate.h"
#include "userCRUD.h"

namespace {

// Test users start with this, so leftovers can be found and removed.
const std::string prefix = "zz_test_";

class AuthenticateTest : public testing::Test {
    protected:
        void SetUp() override { removeTestUsers(); }
        void TearDown() override { removeTestUsers(); }

        void removeTestUsers()
        {
            for (editableUser& user : crud.select())
                if (user.getUsername().rfind(prefix, 0) == 0)
                    crud.remove(user.getID());
        }

        userCRUD     crud;
        authenticate auth;
};

TEST_F(AuthenticateTest, checkCredentials_acceptsCorrectPassword)
{
    crud.insert("viewer", prefix + "kade", "pw");

    EXPECT_EQ(auth.checkCredentials(prefix + "kade", "pw"), 1);
}

TEST_F(AuthenticateTest, checkCredentials_rejectsWrongPassword)
{
    crud.insert("viewer", prefix + "kade", "pw");

    EXPECT_EQ(auth.checkCredentials(prefix + "kade", "wrong"), 0);
}

TEST_F(AuthenticateTest, checkCredentials_rejectsEmptyUsername)
{
    EXPECT_EQ(auth.checkCredentials("", "pw"), -1);
}

TEST_F(AuthenticateTest, checkCredentials_rejectsUnknownUser)
{
    EXPECT_EQ(auth.checkCredentials(prefix + "nobody", "pw"), 0);
}

TEST_F(AuthenticateTest, authenticateLogin_fillsInUserOnSuccess)
{
    crud.insert("builder", prefix + "kade", "pw");
    std::unique_ptr<user> loggedIn;

    EXPECT_EQ(auth.authenticateLogin(prefix + "kade", "pw", loggedIn), 1);
    ASSERT_NE(loggedIn, nullptr);
    EXPECT_EQ(loggedIn->getUsername(), prefix + "kade");
    EXPECT_EQ(loggedIn->getType(), "builder");
}

TEST_F(AuthenticateTest, authenticateLogin_leavesUserEmptyOnFailure)
{
    std::unique_ptr<user> loggedIn;

    EXPECT_EQ(auth.authenticateLogin(prefix + "nobody", "pw", loggedIn), 0);
    EXPECT_EQ(loggedIn, nullptr);
}

} // namespace
