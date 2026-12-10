/*
 * PC Software Deployment Tracker
 *
 * Admin - Page to add, view, update, and delete user accounts
 * dresti, 11/23/2026
 */
#include "manageUsers.h"
#include "myApp.h"

#include <memory>

#include <Wt/WPushButton.h>

namespace {

// The types a user can have.
const char* const userTypes[] = {"admin", "builder", "viewer"};

// Puts the user types into a drop-down box and selects the one given.
void
fillTypeBox(Wt::WComboBox* box, const std::string& selected)
{
    for (const char* type : userTypes)
        box->addItem(type);
    for (int i = 0; i < box->count(); ++i)
        if (box->itemText(i).toUTF8() == selected)
            box->setCurrentIndex(i);
}

// Adds the small label shown above a form field.
void
addLabel(Wt::WContainerWidget* parent, const std::string& text)
{
    Wt::WText* label = parent->addNew<Wt::WText>(text);
    label->addStyleClass("tracker-field-label");
}

} // namespace

manageUsers::manageUsers()
{
    addStyleClass("tracker-page tracker-role-page");

    // Page title
    Wt::WText* title = addNew<Wt::WText>("PC Software Deployment Tracker");
    title->addStyleClass("tracker-title");

    // Logged-in user
    Wt::WText* loggedIn = addNew<Wt::WText>("Logged on as: Admin");
    loggedIn->addStyleClass("tracker-user");

    // Divider
    Wt::WContainerWidget* rule = addNew<Wt::WContainerWidget>();
    rule->addStyleClass("tracker-rule");

    // Redirect back button
    auto backBtn = addNew<Wt::WPushButton>("Back");
    backBtn->addStyleClass("tracker-btn");
    backBtn->clicked().connect(this, &manageUsers::redirectUserBack);

    // Page heading
    Wt::WText* heading = addNew<Wt::WText>("Manage Users");
    heading->addStyleClass("tracker-results-heading");

    // The form on the left, the table on the right
    Wt::WContainerWidget* layout = addNew<Wt::WContainerWidget>();
    layout->addStyleClass("tracker-manage-layout");

    Wt::WContainerWidget* panel = layout->addNew<Wt::WContainerWidget>();
    panel->addStyleClass("tracker-form-panel");

    // The boxes and button for adding a new user.
    addLabel(panel, "Username");
    newUsername = panel->addNew<Wt::WLineEdit>();
    newUsername->setPlaceholderText("Username");
    newUsername->addStyleClass("tracker-form-field");

    addLabel(panel, "Password");
    newPassword = panel->addNew<Wt::WPasswordEdit>();
    newPassword->setPlaceholderText("Password");
    newPassword->addStyleClass("tracker-form-field");

    addLabel(panel, "Type");
    newType = panel->addNew<Wt::WComboBox>();
    newType->addStyleClass("tracker-form-field");
    fillTypeBox(newType, "viewer");

    Wt::WContainerWidget* buttons = panel->addNew<Wt::WContainerWidget>();
    buttons->addStyleClass("tracker-form-buttons");

    auto* addButton = buttons->addNew<Wt::WPushButton>("Add");
    addButton->addStyleClass("tracker-form-submit");
    addButton->clicked().connect(this, &manageUsers::insertUser);

    message = panel->addNew<Wt::WText>();
    message->addStyleClass("tracker-message");

    // The table
    Wt::WContainerWidget* list = layout->addNew<Wt::WContainerWidget>();
    list->addStyleClass("tracker-manage-list");

    table = list->addNew<Wt::WTable>();
    table->addStyleClass("tracker-table");
    table->setHeaderCount(1);

    selectUsers();
}

void
manageUsers::insertUser()
{
    std::string username = newUsername->text().toUTF8();
    std::string password = newPassword->text().toUTF8();
    if (username.empty() || password.empty()) {
        message->setText("Type a username and a password first.");
        return;
    }

    if (sqlInterface.insert(newType->currentText().toUTF8(), username, password) < 0) {
        message->setText("Could not add the user. Is the username already used?");
    } else {
        message->setText("");
        newUsername->setText("");
        newPassword->setText("");
    }
    selectUsers();
}

void
manageUsers::selectUsers()
{
    table->clear();

    // header row
    table->elementAt(0, 0)->addNew<Wt::WText>("Username");
    table->elementAt(0, 1)->addNew<Wt::WText>("Type");
    table->elementAt(0, 2)->addNew<Wt::WText>("Password");

    // One row for each user: the name, a type box, a new password box, and two buttons.
    int row = 1;
    for (editableUser& person : sqlInterface.select()) {
        int         id = person.getID();
        std::string username = person.getUsername();

        table->elementAt(row, 0)->addWidget(std::make_unique<Wt::WText>(
            Wt::WString::fromUTF8(username), Wt::TextFormat::Plain));

        auto* typeBox =
            table->elementAt(row, 1)->addWidget(std::make_unique<Wt::WComboBox>());
        fillTypeBox(typeBox, person.getType());
        typeBox->addStyleClass("tracker-form-field");

        auto* passwordBox =
            table->elementAt(row, 2)->addWidget(std::make_unique<Wt::WPasswordEdit>());
        passwordBox->setPlaceholderText("New password");
        passwordBox->addStyleClass("tracker-form-field");

        auto* updateButton = table->elementAt(row, 3)->addWidget(
            std::make_unique<Wt::WPushButton>("Update"));
        updateButton->addStyleClass("tracker-btn");
        updateButton->clicked().connect([this, username, typeBox, passwordBox] {
            updateUser(
                typeBox->currentText().toUTF8(), username, passwordBox->text().toUTF8());
        });

        auto* deleteButton = table->elementAt(row, 4)->addWidget(
            std::make_unique<Wt::WPushButton>("Delete"));
        deleteButton->addStyleClass("tracker-btn tracker-btn-danger");
        deleteButton->clicked().connect([this, id, username] {
            deleteUser(id, username);
        });

        ++row;
    }
}

void
manageUsers::updateUser(
    const std::string& type, const std::string& username, const std::string& password)
{
    if (password.empty())
        message->setText("Type a new password to update this user.");
    else if (sqlInterface.update(type, username, password) < 0)
        message->setText("Could not update the user.");
    else
        message->setText("");
    selectUsers();
}

void
manageUsers::deleteUser(int id, const std::string& username)
{
    auto app = dynamic_cast<myApp*>(Wt::WApplication::instance());

    if (username == app->session().username)
        message->setText("You can't delete the account you are logged in as.");
    else if (sqlInterface.remove(id) < 0)
        message->setText("Could not delete the user.");
    else
        message->setText("");
    selectUsers();
}

void
manageUsers::redirectUserBack()
{
    goBack.emit();
}
