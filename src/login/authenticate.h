/*
 * PC Software Deployment Tracker
 *
 * Login - Check a username and password against the users table
 * dresti, 11/23/2026
 */
#ifndef AUTHENTICATE_H
#define AUTHENTICATE_H

#include <memory>
#include <string>

#include <mysql/mysql.h>

#include "user.h"

class authenticate {
    public:
        // Opens the database connection (login info comes from ~/.tracker.cnf).
        authenticate();
        ~authenticate();
        authenticate(const authenticate&) = delete;
        authenticate& operator=(const authenticate&) = delete;

        // Checks a username and password.
        // Returns 1 if they match, 0 if not, or -1 on failure.
        int checkCredentials(
            const std::string& username, const std::string& password) const;

        // Checks a login and, if it matches, fills in loggedIn with that user.
        // Returns 1 if they match, 0 if not, or -1 on failure.
        int authenticateLogin(const std::string& username, const std::string& password,
            std::unique_ptr<user>& loggedIn) const;

    private:
        MYSQL* conn;
};

#endif /* AUTHENTICATE_H */
