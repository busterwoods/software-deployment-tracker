/*
 * PC Software Deployment Tracker
 *
 * Admin - Home page for administrators
 * dresti, 11/23/2026
 * snrams, 11/30/2026
 * trwood, 12/01/2026
 */
#include "admin.h"

#include <Wt/WText.h>

admin::admin()
{
    addStyleClass("tracker-page tracker-role-page");

    // Page title
    Wt::WText* title = addNew<Wt::WText>("PC Software Deployment Tracker");
    title->addStyleClass("tracker-title");

    // Logged-in user
    Wt::WText* loggedIn = addNew<Wt::WText>("Logged on as: Admin");
    loggedIn->addStyleClass("tracker-user");

    // Divider
    Wt::WContainerWidget* rule = addNew<Wt::WContainerWidget>();
    rule->addStyleClass("tracker-rule");

    // Admin options
    Wt::WContainerWidget* options = addNew<Wt::WContainerWidget>();
    options->addStyleClass("tracker-role-menu");

    Wt::WText* viewItems = options->addNew<Wt::WText>("View Items as Viewer");
    viewItems->addStyleClass("tracker-menu-option");
    viewItems->clicked().connect(this, &admin::redirectView);

    Wt::WText* manageUsers = options->addNew<Wt::WText>("Manage Users");
    manageUsers->addStyleClass("tracker-menu-option");
    manageUsers->clicked().connect(this, &admin::redirectUsers);

    Wt::WText* manageCategories = options->addNew<Wt::WText>("Manage Categories");
    manageCategories->addStyleClass("tracker-menu-option");
    manageCategories->clicked().connect(this, &admin::redirectCategories);
}

void
admin::redirectUsers()
{
    goManageUser.emit();
}

void
admin::redirectCategories()
{
    goManageCategories.emit();
}

void
admin::redirectView()
{
    goViewer.emit();
}
