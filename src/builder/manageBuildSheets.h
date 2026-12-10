/*
 * PC Software Deployment Tracker
 *
 * Builder - Page to create, edit, and delete build sheets
 * kaesti, 12/6/2026
 */

#ifndef MANAGEBUILDSHEETS_H
#define MANAGEBUILDSHEETS_H

#include <vector>

#include <Wt/WCheckBox.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WSignal.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include "buildCRUD.h"
#include "itemCRUD.h"

class manageBuildSheets : public Wt::WContainerWidget {
    public:
        manageBuildSheets();
        Wt::Signal<>& redirectBack() { return goBack; }

    private:
        void saveSheet();
        void selectSheets();
        void editSheet(int id);
        void deleteSheet(int id);
        void clearForm();
        void backClicked();

        buildCRUD sheetTable;
        itemCRUD  itemTable;
        int       editingId;

        std::vector<Wt::WCheckBox*> itemBoxes;
        std::vector<int>            itemIds;
        Wt::WText*                  message;
        Wt::WTable*                 table;
        Wt::Signal<>                goBack;
};

#endif // MANAGEBUILDSHEETS_H
