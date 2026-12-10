/*
 * PC Software Deployment Tracker
 *
 * Builder - Page to add, edit, and delete software items
 * kaesti, 12/1/2026
 * snrams, 12/2/2026
 */

#include "manageItems.h"

#include <cstdlib>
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

manageItems::manageItems(const user& currentUser) : currentUser{currentUser}, editingId{0}
{
    addStyleClass("tracker-page tracker-role-page");

    // Page title
    Wt::WText* title = addNew<Wt::WText>("PC Software Deployment Tracker");
    title->addStyleClass("tracker-title");

    // Logged-in user
    Wt::WText* loggedIn = addNew<Wt::WText>("Logged on as: Builder");
    loggedIn->addStyleClass("tracker-user");

    // Divider
    Wt::WContainerWidget* rule = addNew<Wt::WContainerWidget>();
    rule->addStyleClass("tracker-rule");

    // Back to the builder home page
    Wt::WPushButton* backButton = addNew<Wt::WPushButton>("Back");
    backButton->addStyleClass("tracker-btn");
    backButton->clicked().connect(this, &manageItems::backClicked);

    // Page heading
    Wt::WText* heading = addNew<Wt::WText>("Manage Software Items");
    heading->addStyleClass("tracker-results-heading");

    // The form on the left, the list of items on the right
    Wt::WContainerWidget* layout = addNew<Wt::WContainerWidget>();
    layout->addStyleClass("tracker-manage-layout");

    // form and editing
    Wt::WContainerWidget* panel = layout->addNew<Wt::WContainerWidget>();
    panel->addStyleClass("tracker-form-panel");

    addLabel(panel, "Name");
    nameBox = panel->addNew<Wt::WLineEdit>();
    nameBox->setPlaceholderText("Name");
    nameBox->addStyleClass("tracker-form-field");

    addLabel(panel, "Version");
    versionBox = panel->addNew<Wt::WLineEdit>();
    versionBox->setPlaceholderText("Version (number)");
    versionBox->addStyleClass("tracker-form-field");

    addLabel(panel, "Source URL");
    urlBox = panel->addNew<Wt::WLineEdit>();
    urlBox->setPlaceholderText("Source URL");
    urlBox->addStyleClass("tracker-form-field");

    addLabel(panel, "License type");
    licenseBox = panel->addNew<Wt::WLineEdit>();
    licenseBox->setPlaceholderText("License type");
    licenseBox->addStyleClass("tracker-form-field");

    // creates category dropdown and fills it
    addLabel(panel, "Category");
    categoryBox = panel->addNew<Wt::WComboBox>();
    categoryBox->addStyleClass("tracker-form-field");
    for (const category& cat : catTable.select())
        categoryBox->addItem(Wt::WString::fromUTF8(cat.getName()));

    addLabel(panel, "Notes");
    notesBox = panel->addNew<Wt::WTextArea>();
    notesBox->setPlaceholderText("Notes, one per line");
    notesBox->addStyleClass("tracker-form-field");

    activeBox = panel->addNew<Wt::WCheckBox>("Active");
    activeBox->addStyleClass("tracker-form-check");
    activeBox->setChecked(true);

    // save and clear buttons
    Wt::WContainerWidget* buttons = panel->addNew<Wt::WContainerWidget>();
    buttons->addStyleClass("tracker-form-buttons");

    Wt::WPushButton* saveButton = buttons->addNew<Wt::WPushButton>("Save");
    saveButton->addStyleClass("tracker-form-submit");
    saveButton->clicked().connect(this, &manageItems::saveItem);
    Wt::WPushButton* clearButton = buttons->addNew<Wt::WPushButton>("Clear");
    clearButton->addStyleClass("tracker-btn");
    clearButton->clicked().connect(this, &manageItems::clearForm);

    message = panel->addNew<Wt::WText>();
    message->addStyleClass("tracker-message");

    // the list of items
    Wt::WContainerWidget* list = layout->addNew<Wt::WContainerWidget>();
    list->addStyleClass("tracker-manage-list");

    table = list->addNew<Wt::WTable>();
    table->addStyleClass("tracker-table");
    table->setHeaderCount(1);

    selectItems();
}

void
manageItems::saveItem()
{
    std::string name = nameBox->text().toUTF8();
    if (name.empty()) {
        message->setText("Type a name for the item.");
        return;
    }

    softItem item;
    item.setID(editingId);
    item.setName(name);
    item.setVersion(std::atoi(versionBox->text().toUTF8().c_str()));
    item.setURL(urlBox->text().toUTF8());
    item.setLicense(licenseBox->text().toUTF8());
    item.setCategory(categoryBox->currentText().toUTF8());
    item.setStatus(activeBox->isChecked());
    item.setEditBuilder(currentUser.getUsername());

    // splits the notes box into one note per line
    std::string notes = notesBox->text().toUTF8();
    std::size_t start = 0;
    while (start < notes.size()) {
        std::size_t end = notes.find('\n', start);
        if (end == std::string::npos)
            end = notes.size();
        if (end > start)
            item.addNote(notes.substr(start, end - start));
        start = end + 1;
    }

    int result;
    if (editingId == 0) {
        result = itemTable.insert(item);
    } else {
        result = itemTable.update(item);
    }

    if (result < 0) {
        message->setText("Could not save the item. Check that a category is chosen.");
    } else {
        clearForm();
        message->setText("Item saved.");
    }
    selectItems();
}

void
manageItems::selectItems()
{
    table->clear();

    // header row
    table->elementAt(0, 0)->addNew<Wt::WText>("Name");
    table->elementAt(0, 1)->addNew<Wt::WText>("Version");
    table->elementAt(0, 2)->addNew<Wt::WText>("Category");
    table->elementAt(0, 3)->addNew<Wt::WText>("Active");

    int row = 1;
    for (const softItem& item : itemTable.select()) {
        int id = item.getID();

        table->elementAt(row, 0)->addNew<Wt::WText>(
            Wt::WString::fromUTF8(item.getName()), Wt::TextFormat::Plain);
        table->elementAt(row, 1)->addNew<Wt::WText>(std::to_string(item.getVersion()));
        table->elementAt(row, 2)->addNew<Wt::WText>(
            Wt::WString::fromUTF8(item.getCategory()), Wt::TextFormat::Plain);
        table->elementAt(row, 3)->addNew<Wt::WText>(item.isActive() ? "Yes" : "No");

        auto* editButton = table->elementAt(row, 4)->addNew<Wt::WPushButton>("Edit");
        editButton->clicked().connect([this, id] {
            editItem(id);
        });

        auto* deleteButton = table->elementAt(row, 5)->addNew<Wt::WPushButton>("Delete");
        deleteButton->clicked().connect([this, id] {
            deleteItem(id);
        });

        ++row;
    }
}

void
manageItems::editItem(int id)
{
    softItem item = itemTable.returnItem(id);
    if (item.getID() == 0) {
        message->setText("That item could not be found.");
        return;
    }

    nameBox->setText(Wt::WString::fromUTF8(item.getName()));
    versionBox->setText(std::to_string(item.getVersion()));
    urlBox->setText(Wt::WString::fromUTF8(item.getURL()));
    licenseBox->setText(Wt::WString::fromUTF8(item.getLicense()));
    categoryBox->setCurrentIndex(
        categoryBox->findText(Wt::WString::fromUTF8(item.getCategory())));
    activeBox->setChecked(item.isActive());

    // puts the notes back together
    std::string notes;
    for (const std::string& note : item.getNotes()) {
        if (!notes.empty())
            notes += "\n";
        notes += note;
    }
    notesBox->setText(Wt::WString::fromUTF8(notes));

    editingId = id;
    message->setText("Editing an item. Click Save to keep changes, or Clear to cancel.");
}

void
manageItems::deleteItem(int id)
{
    if (itemTable.remove(id) < 0) {
        message->setText("Could not delete the item.");
    } else {
        if (editingId == id)
            clearForm();
        message->setText("Item deleted.");
    }
    selectItems();
}

void
manageItems::clearForm()
{
    nameBox->setText("");
    versionBox->setText("");
    urlBox->setText("");
    licenseBox->setText("");
    categoryBox->setCurrentIndex(0);
    notesBox->setText("");
    activeBox->setChecked(true);
    editingId = 0;
    message->setText("");
}

void
manageItems::backClicked()
{
    goBack.emit();
}
