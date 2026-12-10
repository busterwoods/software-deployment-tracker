/*
 * PC Software Deployment Tracker
 *
 * Admin - Page to add, view, update, and delete user accounts
 * dresti, 11/23/2026
 */
#ifndef MANAGEUSERS_H
#define MANAGEUSERS_H

#include <string>

#include <Wt/WComboBox.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WSignal.h>
#include <Wt/WTable.h>
#include <Wt/WText.h>

#include "user.h"
#include "userCRUD.h"

class manageUsers : public Wt::WContainerWidget {
    public:
        manageUsers();
        Wt::Signal<>& redirectBack() { return goBack; }

    private:
        // Adds the user typed into the boxes at the top.
        void insertUser();

        // Fills the table with all the users.
        void selectUsers();

        // Changes the type and the password of a user.
        void updateUser(const std::string& type, const std::string& username,
            const std::string& password);

        // Deletes a user.
        void deleteUser(int id, const std::string& username);

        void redirectUserBack();

        user currentUser;

        userCRUD           sqlInterface;
        Wt::WLineEdit*     newUsername;
        Wt::WPasswordEdit* newPassword;
        Wt::WComboBox*     newType;
        Wt::WText*         message;
        Wt::WTable*        table;
        Wt::Signal<>       goBack;
};

#endif /* MANAGEUSERS_H */
