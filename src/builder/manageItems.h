/*
 * PC Software Deployment Tracker
 *
 * Builder - Page to add, edit, and delete software items
 * kaesti, 12/1/2026
 */

#ifndef MANAGEITEMS_H
#define MANAGEITEMS_H

#include <string>

#include <Wt/WCheckBox.h>
#include <Wt/WComboBox.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WSignal.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>
#include <Wt/WTextArea.h>

#include "catCRUD.h"
#include "itemCRUD.h"
#include "user.h"

class manageItems : public Wt::WContainerWidget {
    public:
        explicit manageItems(const user& currentUser);
        Wt::Signal<>& redirectBack() { return goBack; }

    private:
        void saveItem();
        void selectItems();
        void editItem(int id);
        void deleteItem(int id);
        void clearForm();
        void backClicked();

        user     currentUser;
        itemCRUD itemTable;
        catCRUD  catTable;
        int      editingId;

        Wt::WLineEdit* nameBox;
        Wt::WLineEdit* versionBox;
        Wt::WLineEdit* urlBox;
        Wt::WLineEdit* licenseBox;
        Wt::WComboBox* categoryBox;
        Wt::WTextArea* notesBox;
        Wt::WCheckBox* activeBox;
        Wt::WText*     message;
        Wt::WTable*    table;
        Wt::Signal<>   goBack;
};

#endif // MANAGEITEMS_H
