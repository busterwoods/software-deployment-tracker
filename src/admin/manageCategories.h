/*
 * PC Software Deployment Tracker
 *
 * Admin - Page to add, view, rename, and delete categories
 * dresti, 11/23/2026
 */
#ifndef MANAGECATEGORIES_H
#define MANAGECATEGORIES_H

#include <string>

#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WSignal.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include "catCRUD.h"
#include "user.h"

class manageCategories : public Wt::WContainerWidget {
    public:
        manageCategories();
        Wt::Signal<>& redirectBack() { return goBack; }

    private:
        // Adds the category typed into the box at the top.
        void insertCat();

        // Fills the table with all the categories.
        void selectCat();

        // Renames a category.
        void updateCat(int id, const std::string& name);

        // Deletes a category.
        void deleteCat(int id);

        void redirectUserBack();

        user currentUser;

        catCRUD        sqlInterface;
        Wt::WLineEdit* newName;
        Wt::WText*     message;
        Wt::WTable*    table;
        Wt::Signal<>   goBack;
};

#endif /* MANAGECATEGORIES_H */
