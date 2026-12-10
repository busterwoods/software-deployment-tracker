/*
 * editableUser unit tests
 * trwoods, 11/15/2026
 */
#include <gtest/gtest.h>
#include <string>
#include <utility>

#include "editableUser.h"
#include "user.h"

namespace {

TEST(EditableUser, euser_default_constructor)
{
    editableUser newUser;

    EXPECT_EQ(std::string("N/A"), newUser.getType());
    EXPECT_EQ(std::string("N/A"), newUser.getUsername());
    EXPECT_EQ(-1, newUser.getID());
    EXPECT_EQ(std::string("N/A"), newUser.getPassword());
}

TEST(EditableUser, euser_overloaded_constructor)
{
    editableUser newUser("Admin", "Busterwoods", 1, "admin");

    EXPECT_EQ(std::string("Admin"), newUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newUser.getUsername());
    EXPECT_EQ(1, newUser.getID());
    EXPECT_EQ(std::string("admin"), newUser.getPassword());
}

TEST(EditableUser, euser_copy_constructor)
{
    editableUser newUser("Admin", "Busterwoods", 1, "admin");
    editableUser newerUser(newUser);

    EXPECT_EQ(std::string("Admin"), newUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newUser.getUsername());
    EXPECT_EQ(1, newUser.getID());
    EXPECT_EQ(std::string("admin"), newUser.getPassword());

    EXPECT_EQ(std::string("Admin"), newerUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newerUser.getUsername());
    EXPECT_EQ(1, newerUser.getID());
    EXPECT_EQ(std::string("admin"), newerUser.getPassword());
}

TEST(EditableUser, euser_move_constructor)
{
    editableUser newUser("Admin", "Busterwoods", 1, "admin");
    editableUser newerUser(std::move(newUser));

    EXPECT_EQ(std::string(""), newUser.getType());
    EXPECT_EQ(std::string(""), newUser.getUsername());
    EXPECT_EQ(0, newUser.getID());
    EXPECT_EQ(std::string(""), newUser.getPassword());

    EXPECT_EQ(std::string("Admin"), newerUser.getType());
    EXPECT_EQ(std::string("Busterwoods"), newerUser.getUsername());
    EXPECT_EQ(1, newerUser.getID());
    EXPECT_EQ(std::string("admin"), newerUser.getPassword());
}

}
