/*
 * PC Software Deployment Tracker
 *
 * Unit tests for manageCategories
 * dresti, 11/30/2026
 */
#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <gtest/gtest.h>

#include "catCRUD.h"
#include "manageCategories.h"
#include "user.h"

namespace {

// The test category has this name, so a leftover one can be found and removed.
const std::string testName = "zz_test_page_cat";

void
removeTestCategory(catCRUD& crud)
{
    for (const category& cat : crud.select())
        if (cat.getName() == testName)
            crud.remove(cat.getID());
}

TEST(ManageCategoriesTest, DefaultConstructor)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);

    EXPECT_NO_THROW({ manageCategories page; });
}

TEST(ManageCategoriesTest, ConstructorWithCategory)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);
    catCRUD                    crud;

    removeTestCategory(crud);
    crud.insert(testName);

    EXPECT_NO_THROW({ manageCategories page; });

    removeTestCategory(crud);
}

} // namespace
