/*
 * PC Software Deployment Tracker
 *
 * Admin - Add, read, update, and delete user accounts
 * dresti, 11/22/2026
 */
#include "userCRUD.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <unistd.h>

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

// Returns the type in lowercase, or "" if it is not admin, builder, or viewer.
std::string
cleanType(std::string type)
{
    std::transform(type.begin(), type.end(), type.begin(), [](unsigned char c) {
        return std::tolower(c);
    });
    if (type == "admin" || type == "builder" || type == "viewer")
        return type;
    return "";
}

// Hashes a password with bcrypt. Returns "" on failure.
std::string
hashPassword(const std::string& password)
{
    char hash[128];
    if (crypt_newhash(password.c_str(), "bcrypt,a", hash, sizeof(hash)) != 0)
        return "";
    return hash;
}

} // namespace

userCRUD::userCRUD() : conn(mysql_init(nullptr))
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

userCRUD::~userCRUD()
{
    if (conn != nullptr)
        mysql_close(conn);
}

int
userCRUD::insert(
    const std::string& type, const std::string& username, const std::string& password)
{
    std::string cleanedType = cleanType(type);
    if (conn == nullptr || cleanedType.empty() || username.empty() || password.empty())
        return -1;

    std::string hash = hashPassword(password);
    if (hash.empty())
        return -1;

    std::string sql = "INSERT INTO users (username, password_hash, user_type) VALUES ('" +
                      escape(conn, username) + "', '" + escape(conn, hash) + "', '" +
                      cleanedType + "')";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_insert_id(conn));
}

std::vector<editableUser>
userCRUD::select() const
{
    std::vector<editableUser> users;
    if (conn == nullptr)
        return users;

    if (mysql_query(
            conn, "SELECT id, user_type, username FROM users ORDER BY username") != 0)
        return users;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return users;

    while (MYSQL_ROW row = mysql_fetch_row(result))
        users.emplace_back(row[1], row[2], std::atoi(row[0]), "");

    mysql_free_result(result);
    return users;
}

int
userCRUD::update(
    const std::string& type, const std::string& username, const std::string& password)
{
    std::string cleanedType = cleanType(type);
    if (conn == nullptr || cleanedType.empty() || username.empty() || password.empty())
        return -1;

    std::string hash = hashPassword(password);
    if (hash.empty())
        return -1;

    std::string sql = "UPDATE users SET user_type = '" + cleanedType +
                      "', password_hash = '" + escape(conn, hash) +
                      "' WHERE username = '" + escape(conn, username) + "'";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

int
userCRUD::remove(int id)
{
    if (conn == nullptr)
        return -1;

    std::string sql = "DELETE FROM users WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;
    return static_cast<int>(mysql_affected_rows(conn));
}

editableUser
userCRUD::returnUser(int id) const
{
    if (conn == nullptr)
        return editableUser();

    std::string sql =
        "SELECT id, user_type, username FROM users WHERE id = " + std::to_string(id);
    if (mysql_query(conn, sql.c_str()) != 0)
        return editableUser();

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return editableUser();

    MYSQL_ROW row = mysql_fetch_row(result);
    if (row == nullptr) {
        mysql_free_result(result);
        return editableUser();
    }

    editableUser found(row[1], row[2], std::atoi(row[0]), "");
    mysql_free_result(result);
    return found;
}
