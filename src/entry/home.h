/*
 * PC Software Deployment Tracker
 *
 * Entry - Home page with a button to log in
 * dresti, 11/23/2026
 * trwood, 11/24/2026
 */
#ifndef HOME_H
#define HOME_H

#include <Wt/WContainerWidget.h>
#include <Wt/WPushButton.h>
#include <Wt/WSignal.h>

class home : public Wt::WContainerWidget {
    public:
        home();
        Wt::Signal<>& redirectLogin() { return goLogin; }

    private:
        void             loginBtnClick();
        Wt::Signal<>     goLogin;
        Wt::WPushButton* loginBtn;
};

#endif /* HOME_H */
