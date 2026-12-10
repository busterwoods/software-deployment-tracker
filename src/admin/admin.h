/*
 * PC Software Deployment Tracker
 *
 * Admin - Home page for administrators
 * dresti, 11/23/2026
 * snrams, 11/30/2026
 * trwood, 12/01/2026
 */
#ifndef ADMIN_H
#define ADMIN_H

#include <Wt/WContainerWidget.h>
#include <Wt/WSignal.h>

#include "user.h"

class admin : public Wt::WContainerWidget {
    public:
        explicit admin();
        Wt::Signal<>& redirectViewer() { return goViewer; }
        Wt::Signal<>& redirectManageUser() { return goManageUser; }
        Wt::Signal<>& redirectManageCategories() { return goManageCategories; }

    private:
        void redirectUsers();
        void redirectCategories();
        void redirectView();

        user         currentUser;
        Wt::Signal<> goViewer;
        Wt::Signal<> goManageUser;
        Wt::Signal<> goManageCategories;

        // TODO: Manage Users, Manage Categories, and View Software Items buttons
};

#endif /* ADMIN_H */
