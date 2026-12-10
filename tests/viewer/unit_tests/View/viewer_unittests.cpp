/*
 * PC Software Deployment Tracker
 *
 * Unit tests for view and viewer
 * snrams, 11/23/2026
 */

#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>

#include <gtest/gtest.h>

#include "user.h"
#include "view.h"
#include "viewer.h"

TEST(ViewTest, DefaultConstructor)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);

    EXPECT_NO_THROW({ view testView; });
}

TEST(ViewerTest, DefaultConstructor)
{
    Wt::Test::WTestEnvironment environment;
    Wt::WApplication           app(environment);

    user currentUser("Viewer", "testuser");

    EXPECT_NO_THROW({ viewer testViewer(currentUser); });
}