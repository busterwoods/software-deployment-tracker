/*
 * PC Software Deployment Tracker
 *
 * Viewer - Home page for viewers
 * snrams, 11/19/2026
 */

#ifndef VIEWER_H
#define VIEWER_H

#include <Wt/WContainerWidget.h>
#include <Wt/WSignal.h>

#include "user.h"

namespace Wt {
class WPushButton;
}

class viewer : public Wt::WContainerWidget {
    public:
        explicit viewer(const user& currentUser);
        Wt::Signal<>& redirectBack() { return goBack; }

    private:
        Wt::WPushButton* viewSoftItems;
        user             currentUser;
        Wt::Signal<>     goBack;

        void redirectView();
};

#endif /* VIEWER_H */