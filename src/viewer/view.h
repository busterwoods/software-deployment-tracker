/*
 * PC Software Deployment Tracker
 *
 * Viewer - Page to browse and search software items
 * snrams, 11/23/2026
 */

#ifndef VIEW_H
#define VIEW_H

#include <string>

#include <Wt/WContainerWidget.h>

#include "catCRUD.h"
#include "itemCRUD.h"

namespace Wt {
class WLineEdit;
class WPushButton;
}

class view : public Wt::WContainerWidget {
    public:
        view();

    private:
        Wt::WPushButton* Read;
        Wt::WPushButton* SearchBy;
        Wt::WLineEdit*   SearchField;

        itemCRUD              SQLInterface;
        catCRUD               catTable;
        Wt::WContainerWidget* results;
        Wt::WContainerWidget* list;

        void viewSoftItems();
        void searchSoftItems();
        void searchCategory(const std::string& categoryName);
        void startResults(const std::string& heading);
        void showItem(const softItem& item);
};

#endif /* VIEW_H */