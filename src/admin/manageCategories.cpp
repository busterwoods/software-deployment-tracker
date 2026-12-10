/*
 * PC Software Deployment Tracker
 *
 * Admin - Page to add, view, rename, and delete categories
 * dresti, 11/23/2026
 */
#include "manageCategories.h"

#include <memory>

#include <Wt/WPushButton.h>

namespace {

// Adds the small label shown above a form field.
void
addLabel(Wt::WContainerWidget* parent, const std::string& text)
{
    Wt::WText* label = parent->addNew<Wt::WText>(text);
    label->addStyleClass("tracker-field-label");
}

} // namespace

manageCategories::manageCategories()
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
    backBtn->clicked().connect(this, &manageCategories::redirectUserBack);

    // Page heading
    Wt::WText* heading = addNew<Wt::WText>("Manage Categories");
    heading->addStyleClass("tracker-results-heading");

    // The form on the left, the table on the right
    Wt::WContainerWidget* layout = addNew<Wt::WContainerWidget>();
    layout->addStyleClass("tracker-manage-layout");

    Wt::WContainerWidget* panel = layout->addNew<Wt::WContainerWidget>();
    panel->addStyleClass("tracker-form-panel");

    // The box and button for adding a new category.
    addLabel(panel, "New category");
    newName = panel->addNew<Wt::WLineEdit>();
    newName->setPlaceholderText("New category name");
    newName->addStyleClass("tracker-form-field");

    Wt::WContainerWidget* buttons = panel->addNew<Wt::WContainerWidget>();
    buttons->addStyleClass("tracker-form-buttons");

    auto* addButton = buttons->addNew<Wt::WPushButton>("Add");
    addButton->addStyleClass("tracker-form-submit");
    addButton->clicked().connect(this, &manageCategories::insertCat);

    message = panel->addNew<Wt::WText>();
    message->addStyleClass("tracker-message");

    // The table
    Wt::WContainerWidget* list = layout->addNew<Wt::WContainerWidget>();
    list->addStyleClass("tracker-manage-list");

    table = list->addNew<Wt::WTable>();
    table->addStyleClass("tracker-table");
    table->setHeaderCount(1);

    selectCat();
}

void
manageCategories::insertCat()
{
    std::string name = newName->text().toUTF8();
    if (name.empty()) {
        message->setText("Type a name for the category first.");
        return;
    }

    if (sqlInterface.insert(name) < 0) {
        message->setText("Could not add the category. Is the name already used?");
    } else {
        message->setText("");
        newName->setText("");
    }
    selectCat();
}

void
manageCategories::selectCat()
{
    table->clear();

    // header row
    table->elementAt(0, 0)->addNew<Wt::WText>("Category");

    // One row for each category: its name, a Rename button, and a Delete button.
    int row = 1;
    for (const category& cat : sqlInterface.select()) {
        int   id = cat.getID();
        auto* nameBox = table->elementAt(row, 0)->addWidget(
            std::make_unique<Wt::WLineEdit>(Wt::WString::fromUTF8(cat.getName())));

        auto* renameButton = table->elementAt(row, 1)->addWidget(
            std::make_unique<Wt::WPushButton>("Rename"));
        nameBox->addStyleClass("tracker-form-field");
        renameButton->addStyleClass("tracker-btn");
        renameButton->clicked().connect([this, id, nameBox] {
            updateCat(id, nameBox->text().toUTF8());
        });

        auto* deleteButton = table->elementAt(row, 2)->addWidget(
            std::make_unique<Wt::WPushButton>("Delete"));
        deleteButton->addStyleClass("tracker-btn tracker-btn-danger");
        deleteButton->clicked().connect([this, id] {
            deleteCat(id);
        });

        ++row;
    }
}

void
manageCategories::updateCat(int id, const std::string& name)
{
    if (name.empty())
        message->setText("A category needs a name.");
    else if (sqlInterface.update(id, name) < 0)
        message->setText("Could not rename the category. Is the name already used?");
    else
        message->setText("");
    selectCat();
}

void
manageCategories::deleteCat(int id)
{
    if (sqlInterface.remove(id) < 0)
        message->setText("Could not delete the category. Is it used by software items?");
    else
        message->setText("");
    selectCat();
}

void
manageCategories::redirectUserBack()
{
    goBack.emit();
}
