/*
 * PC Software Deployment Tracker
 *
 * Login - Page where a user enters a username and password
 * dresti, 11/23/2026
 * trwood, 11/25/2026
 */
#ifndef LOGIN_H
#define LOGIN_H

#include <memory>
#include <string>

#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WSignal.h>
#include <Wt/WText.h>

#include "authenticate.h"
#include "user.h"

class login : public Wt::WContainerWidget {
    public:
        login();
        Wt::Signal<>& redirectViewer() { return goViewer; }
        Wt::Signal<>& redirectBuilder() { return goBuilder; }
        Wt::Signal<>& redirectAdmin() { return goAdmin; }

    private:
        void checkCredentials();
        void redirect(const std::string& userType);

        authenticate          authenticator;
        Wt::WLineEdit*        usernameBox;
        Wt::WPasswordEdit*    passBox;
        Wt::WPushButton*      submit;
        Wt::Signal<>          goViewer;
        Wt::Signal<>          goBuilder;
        Wt::Signal<>          goAdmin;
        std::unique_ptr<user> loggedUser;
        Wt::WText*            errorMessage;
};

#endif /* LOGIN_H */
