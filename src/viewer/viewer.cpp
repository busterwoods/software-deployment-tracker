/*
 * PC Software Deployment Tracker
 *
 * Viewer - Home page for viewers
 * snrams, 11/19/2026
 */

#include <Wt/WApplication.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "view.h"
#include "viewer.h"

viewer::viewer(const user& currentUser) : currentUser{currentUser}
{
    Wt::WApplication::instance()->useStyleSheet("styles.css");
    setStyleClass("tracker-page");

    Wt::WText* title = addNew<Wt::WText>("PC Software Deployment Tracker");
    title->setStyleClass("tracker-title");

    // Display logged-in user
    std::string type = currentUser.getType();
    if (!type.empty())
        type[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(type[0])));

    Wt::WText* who = addNew<Wt::WText>("Logged on as: " + type);
    who->setStyleClass("tracker-user");

    addNew<Wt::WContainerWidget>()->setStyleClass("tracker-rule");

    // Admins and builders can go back to their own home page
    if (currentUser.getType() == "admin" || currentUser.getType() == "builder") {
        Wt::WPushButton* back = addNew<Wt::WPushButton>("Back");
        back->setStyleClass("tracker-btn");
        back->clicked().connect(this, [this] {
            goBack.emit();
        });
    }

    // Create button to view software items
    viewSoftItems = addNew<Wt::WPushButton>("View Software Items");
    viewSoftItems->setStyleClass("tracker-btn");
    viewSoftItems->clicked().connect(this, &viewer::redirectView);
}

void
viewer::redirectView()
{
    // Hide the button and display the View page under the header
    viewSoftItems->hide();
    addNew<view>();
}