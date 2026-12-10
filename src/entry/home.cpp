/*
 * PC Software Deployment Tracker
 *
 * Entry - Home page with a button to log in
 * dresti, 11/23/2026
 * trwood, 11/24/2026
 * snrams, 11/30/2026
 */
#include <memory>

#include <Wt/WBreak.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "home.h"

home::home()
{
    addStyleClass("tracker-page tracker-home");

    // Header
    Wt::WContainerWidget* header = addNew<Wt::WContainerWidget>();
    header->addStyleClass("tracker-home-header");

    Wt::WText* title = header->addNew<Wt::WText>("PC Software Deployment Tracker");
    title->addStyleClass("tracker-title");

    loginBtn = header->addNew<Wt::WPushButton>("Login");
    loginBtn->addStyleClass("tracker-home-login");
    loginBtn->clicked().connect(this, &home::loginBtnClick);

    // Divider
    Wt::WContainerWidget* rule = addNew<Wt::WContainerWidget>();
    rule->addStyleClass("tracker-home-rule");

    // Main content
    Wt::WContainerWidget* content = addNew<Wt::WContainerWidget>();
    content->addStyleClass("tracker-home-content");

    Wt::WText* introduction =
        content->addNew<Wt::WText>("This section can include a message about what it "
                                   "does or who it's for. This is tentative and subject "
                                   "to change.");
    introduction->addStyleClass("tracker-home-introduction");

    Wt::WText* announcements = content->addNew<Wt::WText>(
        "This can also be a spot for the company to put "
        "messages out or links to deployed software/buildsheets. "
        "They all request login credentials first before "
        "showing anything.");
    announcements->addStyleClass("tracker-home-announcements");
}

void
home::loginBtnClick()
{
    goLogin.emit();
}
