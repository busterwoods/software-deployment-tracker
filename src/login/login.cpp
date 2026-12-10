/*
 * PC Software Deployment Tracker
 *
 * Login - Page where a user enters a username and password
 * dresti, 11/23/2026
 * trwood, 11/29/2026
 * snrams, 11/30/2026
 */
#include "login.h"
#include "myApp.h"

#include <Wt/WBreak.h>
#include <Wt/WText.h>

login::login()
{
    addStyleClass("tracker-page tracker-login-page");

    // Page title
    Wt::WText* title = addNew<Wt::WText>("PC Software Deployment Tracker");
    title->addStyleClass("tracker-login-title");

    // Login panel
    Wt::WContainerWidget* panel = addNew<Wt::WContainerWidget>();
    panel->addStyleClass("tracker-login-panel");

    Wt::WText* heading = panel->addNew<Wt::WText>("Enter Login Credentials");
    heading->addStyleClass("tracker-login-heading");

    // Username
    Wt::WText* usernameLabel = panel->addNew<Wt::WText>("Username");
    usernameLabel->addStyleClass("tracker-field-label");

    usernameBox = panel->addNew<Wt::WLineEdit>();
    usernameBox->addStyleClass("tracker-login-field");

    // Password
    Wt::WText* passwordLabel = panel->addNew<Wt::WText>("Password");
    passwordLabel->addStyleClass("tracker-field-label");

    passBox = panel->addNew<Wt::WPasswordEdit>();
    passBox->addStyleClass("tracker-login-field");

    // Submit
    submit = panel->addNew<Wt::WPushButton>("Submit");
    submit->addStyleClass("tracker-login-submit");
    submit->clicked().connect(this, &login::checkCredentials);

    // Error message
    errorMessage = panel->addNew<Wt::WText>("Invalid Credentials");
    errorMessage->addStyleClass("tracker-login-error");
    errorMessage->hide();
}

void
login::checkCredentials()
{
    int status;
    status = authenticator.authenticateLogin(
        usernameBox->text().toUTF8(), passBox->text().toUTF8(), loggedUser);

    if (status == 1) {
        auto app = dynamic_cast<myApp*>(Wt::WApplication::instance());
        app->session().userType = loggedUser->getType();
        app->session().username = loggedUser->getUsername();
        redirect(app->session().userType);
    } else {
        errorMessage->show();
    }
}

void
login::redirect(const std::string& userType)
{
    if (std::strncmp("admin", userType.c_str(), 5) == 0) {
        goAdmin.emit();
    } else if (std::strncmp("builder", userType.c_str(), 7) == 0) {
        goBuilder.emit();
    } else if (std::strncmp("viewer", userType.c_str(), 6) == 0) {
        goViewer.emit();
    } else {
        // ERROR, SOMETHING BAD HAPPENED
    }
}
