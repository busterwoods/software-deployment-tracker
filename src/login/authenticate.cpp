/*
 * PC Software Deployment Tracker
 *
 * Login - Check a username and password against the users table
 * dresti, 11/23/2026
 */
#include "authenticate.h"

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

} // namespace

authenticate::authenticate() : conn(mysql_init(nullptr))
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

authenticate::~authenticate()
{
    if (conn != nullptr)
        mysql_close(conn);
}

int
authenticate::checkCredentials(
    const std::string& username, const std::string& password) const
{
    if (conn == nullptr || username.empty() || password.empty())
        return -1;

    std::string sql = "SELECT password_hash FROM users WHERE username = '" +
                      escape(conn, username) + "'";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return -1;

    // No user with this name means the login does not match.
    int       match = 0;
    MYSQL_ROW row = mysql_fetch_row(result);
    if (row != nullptr && crypt_checkpass(password.c_str(), row[0]) == 0)
        match = 1;

    mysql_free_result(result);
    return match;
}

int
authenticate::authenticateLogin(const std::string& username, const std::string& password,
    std::unique_ptr<user>& loggedIn) const
{
    int match = checkCredentials(username, password);
    if (match != 1)
        return match;

    std::string sql =
        "SELECT user_type FROM users WHERE username = '" + escape(conn, username) + "'";
    if (mysql_query(conn, sql.c_str()) != 0)
        return -1;

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == nullptr)
        return -1;

    MYSQL_ROW row = mysql_fetch_row(result);
    if (row == nullptr) {
        mysql_free_result(result);
        return -1;
    }

    loggedIn = std::make_unique<user>(row[0], username);
    mysql_free_result(result);
    return 1;
}
