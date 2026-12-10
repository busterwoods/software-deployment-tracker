/*
 * softItem model unit tests
 * trwoods, 11/15/2026
 */
#include <gtest/gtest.h>
#include <string>
#include <utility>

#include "user.h"

namespace {

TEST(UserModel, user_default_constructor)
{
    user newUser;

    EXPECT_EQ(std::string("N/A"), newUser.getType());
    EXPECT_EQ(std::string("N/A"), newUser.getUsername());
}

TEST(UserModel, user_overloaded_constructor)
{
    user newUser(std::string("Admin"), std::string("Busterwoods"));

    EXPECT_EQ(std::string("Admin"), newUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newUser.getUsername());
}

TEST(UserModel, user_copy_constructor)
{
    user newUser("Admin", "Busterwoods");
    user newerUser(newUser);

    EXPECT_EQ(std::string("Admin"), newUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newUser.getUsername());

    EXPECT_EQ(std::string("Admin"), newerUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newerUser.getUsername());
}

TEST(UserModel, user_move_constructor)
{
    user newUser("Admin", "Busterwoods");
    user newerUser(std::move(newUser));

    EXPECT_EQ(std::string(""), newUser.getType());
    EXPECT_EQ(std::string(""), newUser.getUsername());

    EXPECT_EQ(std::string("Admin"), newerUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newerUser.getUsername());
}

}
