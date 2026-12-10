/*
 * PC Software Deployment Tracker
 *
 * myApp - handles navigation between webpages
 * trwood, 11/25/2026
 * snrams, 11/30/2026
 * kaesti, 12/6/2026
 */
#ifndef MYAPP_H
#define MYAPP_H

#include <Wt/WApplication.h>
#include <Wt/WStackedWidget.h>

namespace Wt {
class WStackedWidget;
}
class home;
class login;
class admin;
class builder;
class viewer;
class manageUsers;
class manageBuildSheets;
class manageCategories;
class manageItems;

struct Session {
        std::string userType = "N/A";
        std::string username = "N/A";
};

class myApp : public Wt::WApplication {
    public:
        Session& session() { return sessionInfo; }
        explicit myApp(const Wt::WEnvironment& env);

    private:
        Session             sessionInfo;
        Wt::WStackedWidget* stack;

        home*              homePage;         // Home Page
        login*             loginPage;        // Login Page
        admin*             adminPage;        // Admin Page
        builder*           builderPage;      // Builder Page
        viewer*            viewerPage;       // Viewer Page
        manageUsers*       manageUserPage;   // Manage Users Page
        manageBuildSheets* manageSheetsPage; // Manage Build Sheets Page
        manageCategories*  manageCatPage;    // Manage Categories page
        manageItems*       manageItemsPage;  // ManageItems Page

        void showLogin();
        void showAdmin();
        void showBuilder();
        void showViewer();
        void showBack();
        void showManageUsers();
        void showManageBuildSheets();
        void showManageCategories();
        void showManageItems();
};

#endif // MYAPP_H
