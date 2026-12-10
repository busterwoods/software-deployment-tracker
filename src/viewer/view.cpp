/*
 * PC Software Deployment Tracker
 *
 * Viewer - Page to browse and search software items
 * snrams, 11/23/2026
 * snrams, 12/2/2026
 */

#include <string>
#include <vector>

#include <Wt/WAnchor.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLineEdit.h>
#include <Wt/WLink.h>
#include <Wt/WPushButton.h>
#include <Wt/WString.h>
#include <Wt/WText.h>

#include "softItem.h"
#include "view.h"

namespace {

// Shows one labeled line of plain text, so item data is never read as HTML.
void
addLine(Wt::WContainerWidget* parent, const std::string& label, const std::string& value)
{
    Wt::WContainerWidget* line = parent->addNew<Wt::WContainerWidget>();
    line->setStyleClass("tracker-line");

    Wt::WText* key = line->addNew<Wt::WText>(label, Wt::TextFormat::Plain);
    key->setStyleClass("tracker-line-label");
    line->addNew<Wt::WText>(value, Wt::TextFormat::Plain);
}

// Shows a labeled web address. Only http and https addresses become links, so a
// stored "javascript:" address is shown as plain text and never run.
void
addLink(Wt::WContainerWidget* parent, const std::string& label, const std::string& url)
{
    Wt::WContainerWidget* line = parent->addNew<Wt::WContainerWidget>();
    line->setStyleClass("tracker-line");

    Wt::WText* key = line->addNew<Wt::WText>(label, Wt::TextFormat::Plain);
    key->setStyleClass("tracker-line-label");

    if (url.rfind("http://", 0) == 0 || url.rfind("https://", 0) == 0) {
        Wt::WLink link(url);
        link.setTarget(Wt::LinkTarget::NewWindow);

        Wt::WAnchor* anchor = line->addNew<Wt::WAnchor>(link, url);
        anchor->setTextFormat(Wt::TextFormat::Plain);
    } else {
        line->addNew<Wt::WText>(url, Wt::TextFormat::Plain);
    }
}

// Shows a small rounded tag, like a category or version.
void
addTag(Wt::WContainerWidget* parent, const std::string& text)
{
    Wt::WText* tag = parent->addNew<Wt::WText>(text, Wt::TextFormat::Plain);
    tag->setStyleClass("tracker-tag");
}

// Shows the message for when there is nothing to list.
void
addEmpty(Wt::WContainerWidget* parent, const std::string& text)
{
    Wt::WText* empty = parent->addNew<Wt::WText>(text);
    empty->setStyleClass("tracker-empty");
}

} // namespace

view::view()
{
    setStyleClass("tracker-layout");

    // Left column: the search box, the buttons, and the categories
    Wt::WContainerWidget* side = addNew<Wt::WContainerWidget>();
    side->setStyleClass("tracker-side");

    SearchField = side->addNew<Wt::WLineEdit>();
    SearchField->setPlaceholderText("Search Software by category");
    SearchField->setStyleClass("tracker-search");
    SearchField->enterPressed().connect(this, &view::searchSoftItems);

    SearchBy = side->addNew<Wt::WPushButton>("Search");
    SearchBy->setStyleClass("tracker-btn tracker-btn-primary");
    SearchBy->clicked().connect(this, &view::searchSoftItems);

    Read = side->addNew<Wt::WPushButton>("View All Software Items");
    Read->setStyleClass("tracker-btn");
    Read->clicked().connect(this, &view::viewSoftItems);

    // Clicking a category searches it
    Wt::WText* categories = side->addNew<Wt::WText>("Categories");
    categories->setStyleClass("tracker-side-heading");

    for (const category& cat : catTable.select()) {
        std::string name = cat.getName();

        Wt::WText* entry = side->addNew<Wt::WText>(name, Wt::TextFormat::Plain);
        entry->setStyleClass("tracker-category");
        entry->clicked().connect(this, [this, name] {
            SearchField->setText(Wt::WString::fromUTF8(name));
            searchCategory(name);
        });
    }

    // Right column: the results
    results = addNew<Wt::WContainerWidget>();
    results->setStyleClass("tracker-main");
}

void
view::viewSoftItems()
{
    startResults("All Software items:");

    std::vector<softItem> items = SQLInterface.selectSorted("name");

    bool found = false;

    for (const softItem& item : items) {
        if (item.isActive()) {
            found = true;
            showItem(item);
        }
    }

    if (!found) {
        addEmpty(list, "No active software items found.");
    }
}

void
view::searchSoftItems()
{
    searchCategory(SearchField->text().toUTF8());
}

void
view::searchCategory(const std::string& categoryName)
{
    startResults(categoryName + " Software items:");

    std::vector<softItem> items = SQLInterface.selectSorted("name");

    bool found = false;

    for (const softItem& item : items) {
        if (item.isActive() && item.getCategory() == categoryName) {
            found = true;
            showItem(item);
        }
    }

    if (!found) {
        addEmpty(list, "No software items found in that category.");
    }
}

void
view::startResults(const std::string& heading)
{
    results->clear();

    Wt::WText* title = results->addNew<Wt::WText>(heading, Wt::TextFormat::Plain);
    title->setStyleClass("tracker-results-heading");

    list = results->addNew<Wt::WContainerWidget>();
    list->setStyleClass("tracker-items");
}

void
view::showItem(const softItem& item)
{
    Wt::WContainerWidget* card = list->addNew<Wt::WContainerWidget>();
    card->setStyleClass("tracker-card");

    Wt::WText* name = card->addNew<Wt::WText>(item.getName(), Wt::TextFormat::Plain);
    name->setStyleClass("tracker-name");

    Wt::WContainerWidget* tags = card->addNew<Wt::WContainerWidget>();
    tags->setStyleClass("tracker-tags");
    addTag(tags, item.getCategory());
    addTag(tags, "Version " + std::to_string(item.getVersion()));

    addLink(card, "Source:", item.getURL());
    addLine(card, "License:", item.getLicense());
    addLine(card, "Last edited:", item.getEditDate() + " " + item.getEditTime());

    // puts the notes together on one line
    std::string notes;
    for (const std::string& note : item.getNotes()) {
        if (!notes.empty())
            notes += "; ";
        notes += note;
    }
    if (!notes.empty())
        addLine(card, "Notes:", notes);
}