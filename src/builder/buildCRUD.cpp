/*
 * PC Software Deployment Tracker
 *
 * Builder - add, read, update, and delete build sheets
 * kaesti, 11/25/2026
 * dresti, 11/29/2026
 */

#include "buildCRUD.h"

#include <cstdlib>
#include <utility>

namespace {

// Saves which items are on a build sheet. Returns false if one could not be saved.
bool
saveItems(MYSQL* conn, int sheetId, const buildSheet& sheet)
{
    for (const softItem& item : sheet.getItems()) {
        std::string sql = "INSERT INTO build_sheet_items (sheet_id, item_id) VALUES (" +
                          std::to_string(sheetId) + ", " + std::to_string(item.getID()) +
                          ")";
        if (mysql_query(conn, sql.c_str()) != 0)
            return false;
    }
    return true;
}

// Removes all the items from a build sheet. Returns false on failure.
bool
clearItems(MYSQL* conn, int sheetId)
{
    std::string sql =
        "DELETE FROM build_sheet_items WHERE sheet_id = " + std::to_string(sheetId);
    return mysql_query(conn, sql.c_str()) == 0;
}

// Checks if a build sheet with this id is in the database.
bool
sheetExists(MYSQL* conn, int id)
{
    std::string sql = "SELECT id FROM build_sheets WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return false;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return false;

    bool found = mysql_num_rows(result) > 0;
    mysql_free_result(result);
    return found;
}

} // namespace

buildCRUD::buildCRUD() : conn(mysql_init(nullptr))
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

buildCRUD::~buildCRUD()
{
    if (conn != nullptr)
        mysql_close(conn);
}

int
buildCRUD::insert(const buildSheet& sheet)
{
    if (conn == nullptr)
        return -1;

    if (mysql_query(conn, "INSERT INTO build_sheets (datetime_created) VALUES (NOW())") !=
        0)
        return -1;
    int id = static_cast<int>(mysql_insert_id(conn));

    // If an item can not be saved, take the build sheet back out.
    if (!saveItems(conn, id, sheet)) {
        remove(id);
        return -1;
    }
    return id;
}

std::vector<buildSheet>
buildCRUD::select() const
{
    return query("ORDER BY id");
}

int
buildCRUD::update(const buildSheet& sheet)
{
    if (conn == nullptr)
        return -1;
    if (!sheetExists(conn, sheet.getID()))
        return 0;

    if (!clearItems(conn, sheet.getID()) || !saveItems(conn, sheet.getID(), sheet))
        return -1;
    return 1;
}

int
buildCRUD::remove(int id)
{
    if (conn == nullptr || !clearItems(conn, id))
        return -1;

    std::string sql = "DELETE FROM build_sheets WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

buildSheet
buildCRUD::returnSheet(int id) const
{
    std::vector<buildSheet> sheets = query("WHERE id = " + std::to_string(id));
    if (sheets.empty())
        return buildSheet();
    return buildSheet(std::move(sheets[0]));
}

std::vector<buildSheet>
buildCRUD::query(const std::string& tail) const
{
    std::vector<buildSheet> sheets;
    if (conn == nullptr)
        return sheets;

    std::string sql =
        "SELECT id, DATE(datetime_created), TIME(datetime_created) FROM build_sheets " +
        tail;
    if (mysql_query(conn, sql.c_str()) != 0)
        return sheets;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return sheets;

    while (MYSQL_ROW row = mysql_fetch_row(result)) {
        sheets.emplace_back();
        sheets.back().setID(std::atoi(row[0]));
        sheets.back().setCreatedDate(row[1] != nullptr ? row[1] : "");
        sheets.back().setCreatedTime(row[2] != nullptr ? row[2] : "");
    }
    mysql_free_result(result);

    // Add the items of each build sheet, in the order they were added to the database.
    for (buildSheet& sheet : sheets) {
        std::string itemSql = "SELECT item_id FROM build_sheet_items WHERE sheet_id = " +
                              std::to_string(sheet.getID()) + " ORDER BY item_id";
        if (mysql_query(conn, itemSql.c_str()) != 0)
            continue;

        MYSQL_RES* itemResult = mysql_store_result(conn);
        if (itemResult == nullptr)
            continue;

        while (MYSQL_ROW row = mysql_fetch_row(itemResult))
            sheet.addItem(itemTable.returnItem(std::atoi(row[0])));
        mysql_free_result(itemResult);
    }
    return sheets;
}
