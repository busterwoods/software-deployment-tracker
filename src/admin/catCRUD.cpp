/*
 * PC Software Deployment Tracker
 *
 * Model - Add, read, rename, and delete categories
 * dresti, 11/17/2026
 */
#include "catCRUD.h"

#include <cstdlib>

namespace {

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

} // namespace

catCRUD::catCRUD() : conn(mysql_init(nullptr))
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

catCRUD::~catCRUD()
{
    if (conn != nullptr)
        mysql_close(conn);
}

int
catCRUD::insert(const std::string& name)
{
    if (conn == nullptr || name.empty())
        return -1;

    std::string sql =
        "INSERT INTO categories (name) VALUES ('" + escape(conn, name) + "')";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_insert_id(conn));
}

std::vector<category>
catCRUD::select() const
{
    std::vector<category> categories;
    if (conn == nullptr)
        return categories;

    if (mysql_query(conn, "SELECT id, name FROM categories ORDER BY name") != 0)
        return categories;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return categories;

    while (MYSQL_ROW row = mysql_fetch_row(result))
        categories.emplace_back(std::atoi(row[0]), row[1]);

    mysql_free_result(result);
    return categories;
}

int
catCRUD::update(int id, const std::string& name)
{
    if (conn == nullptr || name.empty())
        return -1;

    std::string sql = "UPDATE categories SET name = '" + escape(conn, name) +
                      "' WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

int
catCRUD::remove(int id)
{
    if (conn == nullptr)
        return -1;

    std::string sql = "DELETE FROM categories WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

category
catCRUD::returnCat(int id) const
{
    if (conn == nullptr)
        return category(-1, "");

    std::string sql = "SELECT id, name FROM categories WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return category(-1, "");

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return category(-1, "");

    category found(-1, "");
    if (MYSQL_ROW row = mysql_fetch_row(result))
        found = category(std::atoi(row[0]), row[1]);

    mysql_free_result(result);
    return found;
}
