/*
 * PC Software Deployment Tracker
 *
 * Builder - Page to create, edit, and delete build sheets
 * kaesti, 12/06/2026
 */

#include "manageBuildSheets.h"

#include <string>

#include <Wt/WPushButton.h>
#include <Wt/WString.h>

namespace {

// Adds the small label shown above a form field.
void
addLabel(Wt::WContainerWidget* parent, const std::string& text)
{
    Wt::WText* label = parent->addNew<Wt::WText>(text);
    label->addStyleClass("tracker-field-label");
}

} // namespace

manageBuildSheets::manageBuildSheets() : editingId{0}
{
    addStyleClass("tracker-page tracker-role-page");
    addNew<Wt::WText>("PC Software Deployment Tracker")->addStyleClass("tracker-title");
    addNew<Wt::WText>("Logged on as: Builder")->addStyleClass("tracker-user");
    addNew<Wt::WContainerWidget>()->addStyleClass("tracker-rule");

    Wt::WPushButton* backButton = addNew<Wt::WPushButton>("Back");
    backButton->addStyleClass("tracker-btn");
    backButton->clicked().connect(this, &manageBuildSheets::backClicked);

    addNew<Wt::WText>("Manage Build Sheets")->addStyleClass("tracker-results-heading");

    // form on the left, list of build sheets on the right
    Wt::WContainerWidget* layout = addNew<Wt::WContainerWidget>();
    layout->addStyleClass("tracker-manage-layout");
    Wt::WContainerWidget* panel = layout->addNew<Wt::WContainerWidget>();
    panel->addStyleClass("tracker-form-panel");

    // one checkbox for every software item
    addLabel(panel, "Software items");
    for (const softItem& item : itemTable.select()) {
        Wt::WCheckBox* box =
            panel->addNew<Wt::WCheckBox>(Wt::WString::fromUTF8(item.getName()));
        box->addStyleClass("tracker-form-check");
        itemBoxes.push_back(box);
        itemIds.push_back(item.getID());
    }

    Wt::WContainerWidget* buttons = panel->addNew<Wt::WContainerWidget>();
    buttons->addStyleClass("tracker-form-buttons");

    Wt::WPushButton* saveButton = buttons->addNew<Wt::WPushButton>("Save");
    saveButton->addStyleClass("tracker-form-submit");
    saveButton->clicked().connect(this, &manageBuildSheets::saveSheet);

    Wt::WPushButton* clearButton = buttons->addNew<Wt::WPushButton>("Clear");
    clearButton->addStyleClass("tracker-btn");
    clearButton->clicked().connect(this, &manageBuildSheets::clearForm);

    message = panel->addNew<Wt::WText>();
    message->addStyleClass("tracker-message");

    Wt::WContainerWidget* list = layout->addNew<Wt::WContainerWidget>();
    list->addStyleClass("tracker-manage-list");

    table = layout->addNew<Wt::WTable>();
    table->addStyleClass("tracker-table");
    table->setHeaderCount(1);

    selectSheets();
}

void
manageBuildSheets::saveSheet()
{
    // add every checked item to the sheet
    buildSheet sheet;
    for (size_t i = 0; i < itemBoxes.size(); ++i) {
        if (itemBoxes[i]->isChecked())
            sheet.addItem(itemTable.returnItem(itemIds[i]));
    }

    if (sheet.getItems().empty()) {
        message->setText("Pick at least one software item.");
        return;
    }

    int result;
    if (editingId == 0) {
        result = sheetTable.insert(sheet);
    } else {
        sheet.setID(editingId);
        result = sheetTable.update(sheet);
    }

    if (result <= 0) {
        message->setText("Could not save the build sheet.");
        return;
    }
    clearForm();
    message->setText("Build sheet saved.");
    selectSheets();
}

void
manageBuildSheets::selectSheets()
{
    table->clear();
    table->elementAt(0, 0)->addNew<Wt::WText>("Created");
    table->elementAt(0, 1)->addNew<Wt::WText>("Software Items");

    int row = 1;
    for (const buildSheet& sheet : sheetTable.select()) {
        int id = sheet.getID();

        // item names separated by commas
        std::string names;
        for (const softItem& item : sheet.getItems()) {
            if (!names.empty())
                names += ", ";
            names += item.getName();
        }

        table->elementAt(row, 0)->addNew<Wt::WText>(
            sheet.getCreatedDate() + " " + sheet.getCreatedTime());
        table->elementAt(row, 1)->addNew<Wt::WText>(
            Wt::WString::fromUTF8(names), Wt::TextFormat::Plain);
        auto* editButton = table->elementAt(row, 2)->addNew<Wt::WPushButton>("Edit");
        editButton->addStyleClass("tracker-btn");
        editButton->clicked().connect([this, id] {
            editSheet(id);
        });

        auto* deleteButton = table->elementAt(row, 3)->addNew<Wt::WPushButton>("Delete");
        deleteButton->addStyleClass("tracker-btn tracker-btn-danger");
        deleteButton->clicked().connect([this, id] {
            deleteSheet(id);
        });
        ++row;
    }
}

void
manageBuildSheets::editSheet(int id)
{
    buildSheet sheet = sheetTable.returnSheet(id);
    clearForm();

    // check the boxes for the items on this sheet
    for (const softItem& item : sheet.getItems()) {
        for (size_t i = 0; i < itemIds.size(); ++i) {
            if (itemIds[i] == item.getID())
                itemBoxes[i]->setChecked(true);
        }
    }

    editingId = id;
    message->setText("Editing a build sheet. Click Save to keep changes.");
}

void
manageBuildSheets::deleteSheet(int id)
{
    if (sheetTable.remove(id) < 0) {
        message->setText("Could not delete the build sheet.");
        return;
    }
    clearForm();
    message->setText("Build sheet deleted.");
    selectSheets();
}

void
manageBuildSheets::clearForm()
{
    for (Wt::WCheckBox* box : itemBoxes)
        box->setChecked(false);
    editingId = 0;
    message->setText("");
}

void
manageBuildSheets::backClicked()
{
    goBack.emit();
}
