/*
 * PC Software Deployment Tracker
 *
 * Viewer - Add, read, update, and delete software items
 * dresti, 11/19/2026
 */
#include "itemCRUD.h"

#include <cstdlib>
#include <utility>

namespace {

// The start of every query that reads items. The category and the username are
// looked up from their tables.
const std::string selectItems =
    "SELECT i.id, i.name, i.version, i.source_url, i.license_type, c.name, i.notes, "
    "i.active, DATE(i.last_edited), TIME(i.last_edited), u.username "
    "FROM software_items i JOIN categories c ON c.id = i.category "
    "LEFT JOIN users u ON u.id = i.last_edited_by ";

// Makes a string safe to put inside quotes in an SQL command.
std::string
escape(MYSQL* conn, const std::string& text)
{
    std::string   out(text.size() * 2 + 1, '\0');
    unsigned long len =
        mysql_real_escape_string(conn, out.data(), text.c_str(), text.size());
    out.resize(len);
    return out;
}

// Turns a database value into a string (empty if the value is NULL).
std::string
toText(const char* value)
{
    return value != nullptr ? value : "";
}

// The notes are saved in the database as one text, with one note per line.
std::string
joinNotes(const softItem& item)
{
    std::string joined;
    for (const std::string& note : item.getNotes()) {
        if (!joined.empty())
            joined += "\n";
        joined += note;
    }
    return joined;
}

// Fills in a softItem from one row of the selectItems query.
void
fillItem(softItem& item, MYSQL_ROW row)
{
    item.setID(std::atoi(row[0]));
    item.setName(toText(row[1]));
    item.setVersion(std::atoi(toText(row[2]).c_str()));
    item.setURL(toText(row[3]));
    item.setLicense(toText(row[4]));
    item.setCategory(toText(row[5]));
    item.setStatus(toText(row[7]) == "1");
    item.setEditDate(toText(row[8]));
    item.setEditTime(toText(row[9]));
    item.setEditBuilder(toText(row[10]));

    // Split the saved notes back into one note per line.
    std::string notes = toText(row[6]);
    std::size_t start = 0;
    while (start < notes.size()) {
        std::size_t end = notes.find('\n', start);
        if (end == std::string::npos)
            end = notes.size();
        item.addNote(notes.substr(start, end - start));
        start = end + 1;
    }
}

// The category and the last editor are saved as ids, so they are looked up by name.
std::string
categoryId(MYSQL* conn, const softItem& item)
{
    return "(SELECT id FROM categories WHERE name = '" +
           escape(conn, item.getCategory()) + "')";
}

std::string
builderId(MYSQL* conn, const softItem& item)
{
    return "(SELECT id FROM users WHERE username = '" +
           escape(conn, item.getEditBuilder()) + "')";
}

} // namespace

itemCRUD::itemCRUD() : conn(mysql_init(nullptr))
{
    if (conn == nullptr)
        return;

    const char* home = std::getenv("HOME");
    std::string file = std::string(home != nullptr ? home : "") + "/.tracker.cnf";
    mysql_options(conn, MYSQL_READ_DEFAULT_FILE, file.c_str());
    mysql_options(conn, MYSQL_READ_DEFAULT_GROUP, "client");

    if (mysql_real_connect(conn, nullptr, nullptr, nullptr, nullptr, 0, nullptr, 0) ==
        nullptr) {
        mysql_close(conn);
        conn = nullptr;
    }
}

itemCRUD::~itemCRUD()
{
    if (conn != nullptr)
        mysql_close(conn);
}

int
itemCRUD::insert(const softItem& item)
{
    if (conn == nullptr || item.getName().empty())
        return -1;

    std::string sql =
        "INSERT INTO software_items (name, version, source_url, license_type, category, "
        "notes, active, last_edited, last_edited_by) VALUES ('" +
        escape(conn, item.getName()) + "', '" + std::to_string(item.getVersion()) +
        "', '" + escape(conn, item.getURL()) + "', '" + escape(conn, item.getLicense()) +
        "', " + categoryId(conn, item) + ", '" + escape(conn, joinNotes(item)) + "', " +
        (item.isActive() ? "TRUE" : "FALSE") + ", NOW(), " + builderId(conn, item) + ")";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_insert_id(conn));
}

std::vector<softItem>
itemCRUD::select() const
{
    return query(selectItems + "ORDER BY i.id");
}

std::vector<softItem>
itemCRUD::selectSorted(const std::string& column) const
{
    // Only these columns are allowed, so nothing else can be put into the command.
    std::string order = "i.name";
    if (column == "version")
        order = "i.version";
    else if (column == "category")
        order = "c.name";
    else if (column == "license_type")
        order = "i.license_type";
    else if (column == "last_edited")
        order = "i.last_edited";

    return query(selectItems + "ORDER BY " + order);
}

int
itemCRUD::update(const softItem& item)
{
    if (conn == nullptr || item.getName().empty())
        return -1;

    std::string sql =
        "UPDATE software_items SET name = '" + escape(conn, item.getName()) +
        "', version = '" + std::to_string(item.getVersion()) + "', source_url = '" +
        escape(conn, item.getURL()) + "', license_type = '" +
        escape(conn, item.getLicense()) + "', category = " + categoryId(conn, item) +
        ", notes = '" + escape(conn, joinNotes(item)) +
        "', active = " + (item.isActive() ? "TRUE" : "FALSE") +
        ", last_edited = NOW(), last_edited_by = " + builderId(conn, item) +
        " WHERE id = " + std::to_string(item.getID());
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

int
itemCRUD::remove(int id)
{
    if (conn == nullptr)
        return -1;

    std::string sql = "DELETE FROM software_items WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

softItem
itemCRUD::returnItem(int id) const
{
    std::vector<softItem> items =
        query(selectItems + "WHERE i.id = " + std::to_string(id));
    if (items.empty())
        return softItem();
    return softItem(std::move(items[0]));
}

std::vector<softItem>
itemCRUD::query(const std::string& sql) const
{
    std::vector<softItem> items;
    if (conn == nullptr || mysql_query(conn, sql.c_str()) != 0)
        return items;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return items;

    while (MYSQL_ROW row = mysql_fetch_row(result)) {
        items.emplace_back();
        fillItem(items.back(), row);
    }

    mysql_free_result(result);
    return items;
}
