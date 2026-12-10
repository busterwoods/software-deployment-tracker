/*
 * PC Software Deployment Tracker
 *
 * Builder - home page for builders
 * kaesti, 11/25/2026
 * snrams, 11/30/2026
 */

#ifndef BUILDER_H
#define BUILDER_H

#include "user.h"
#include <Wt/WContainerWidget.h>
#include <Wt/WSignal.h>
#include <Wt/WText.h>

class builder : public Wt::WContainerWidget {
    public:
        builder();
        Wt::Signal<>& redirectViewer() { return goViewer; }
        Wt::Signal<>& redirectManageItems() { return goItems; }
        Wt::Signal<>& redirectManageBuildSheets() { return goBuildSheets; }

    private:
        void redirectItems();
        void redirectBuildSheets();
        void redirectView();

        user         currentUser;
        Wt::Signal<> goViewer;
        Wt::Signal<> goItems;
        Wt::Signal<> goBuildSheets;
};

#endif // BUILDER_H
