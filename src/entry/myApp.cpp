/*
 * PC Software Deployment Tracker
 *
 * myApp - manages navigation between webpages
 * trwood, 11/25/2026
 * snrams, 11/30/2026
 * kaesti, 12/6/2026
 */
#include <Wt/WStackedWidget.h>
#include <memory>

#include "admin.h"
#include "builder.h"
#include "home.h"
#include "login.h"
#include "manageBuildSheets.h"
#include "manageCategories.h"
#include "manageItems.h"
#include "manageUsers.h"
#include "myApp.h"
#include "user.h"
#include "viewer.h"

myApp::myApp(const Wt::WEnvironment& env) : Wt::WApplication{env}
{
    useStyleSheet("styles.css");
    stack = root()->addNew<Wt::WStackedWidget>();

    homePage = stack->addNew<home>();
    loginPage = stack->addNew<login>();
    adminPage = stack->addNew<admin>();
    builderPage = stack->addNew<builder>();
    viewerPage = nullptr;
    manageUserPage = stack->addNew<manageUsers>();
    manageCatPage = stack->addNew<manageCategories>();
    manageItemsPage = nullptr;
    manageSheetsPage = nullptr;

    homePage->redirectLogin().connect(this, &myApp::showLogin);
    loginPage->redirectAdmin().connect(this, &myApp::showAdmin);
    loginPage->redirectBuilder().connect(this, &myApp::showBuilder);
    loginPage->redirectViewer().connect(this, &myApp::showViewer);
    adminPage->redirectViewer().connect(this, &myApp::showViewer);
    adminPage->redirectManageUser().connect(this, &myApp::showManageUsers);
    adminPage->redirectManageCategories().connect(this, &myApp::showManageCategories);
    builderPage->redirectViewer().connect(this, &myApp::showViewer);
    manageUserPage->redirectBack().connect(this, &myApp::showBack);
    manageCatPage->redirectBack().connect(this, &myApp::showBack);
    builderPage->redirectManageItems().connect(this, &myApp::showManageItems);
    builderPage->redirectManageBuildSheets().connect(this, &myApp::showManageBuildSheets);

    stack->setCurrentWidget(homePage);
}

void
myApp::showLogin()
{
    stack->setCurrentWidget(loginPage);
}

void
myApp::showAdmin()
{
    stack->setCurrentWidget(adminPage);
}

void
myApp::showBuilder()
{
    stack->setCurrentWidget(builderPage);
}

void
myApp::showViewer()
{
    // The viewer page is rebuilt every time, so it starts at the top and shows
    // whoever is logged in now
    if (viewerPage != nullptr) {
        stack->removeWidget(viewerPage).reset();
    }

    viewerPage = stack->addNew<viewer>(user(session().userType, session().username));
    viewerPage->redirectBack().connect(this, &myApp::showBack);
    stack->setCurrentWidget(viewerPage);
}

void
myApp::showBack()
{
    // Admins and builders go back to their own home page
    if (session().userType == "admin") {
        showAdmin();
    } else if (session().userType == "builder") {
        showBuilder();
    }
}

void
myApp::showManageUsers()
{
    stack->setCurrentWidget(manageUserPage);
}

void
myApp::showManageCategories()
{
    stack->setCurrentWidget(manageCatPage);
}

void
myApp::showManageItems()
{
    // Rebuilt every time, so it has the logged-in builder and the latest items
    if (manageItemsPage != nullptr) {
        stack->removeWidget(manageItemsPage).reset();
    }

    manageItemsPage =
        stack->addNew<manageItems>(user(session().userType, session().username));
    manageItemsPage->redirectBack().connect(this, &myApp::showBuilder);
    stack->setCurrentWidget(manageItemsPage);
}

void
myApp::showManageBuildSheets()
{
    // Rebuilt every time, so the checkboxes show the latest software items
    if (manageSheetsPage != nullptr) {
        stack->removeWidget(manageSheetsPage).reset();
    }

    manageSheetsPage = stack->addNew<manageBuildSheets>();
    manageSheetsPage->redirectBack().connect(this, &myApp::showBuilder);
    stack->setCurrentWidget(manageSheetsPage);
}
