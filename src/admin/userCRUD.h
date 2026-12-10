/*
 * PC Software Deployment Tracker
 *
 * Admin - Add, read, update, and delete user accounts
 * dresti, 11/22/2026
 */
#ifndef USERCRUD_H
#define USERCRUD_H

#include <string>
#include <vector>

#include <mysql/mysql.h>

#include "editableUser.h"

class userCRUD {
    public:
        // Opens the database connection (login info comes from ~/.tracker.cnf).
        userCRUD();
        ~userCRUD();
        userCRUD(const userCRUD&) = delete;
        userCRUD& operator=(const userCRUD&) = delete;

        // Adds a user. The type must be admin, builder, or viewer. The password is
        // hashed before it is saved. Returns the new id, or -1 on failure.
        int insert(const std::string& type, const std::string& username,
            const std::string& password);

        // Returns all users (the password field is left empty).
        std::vector<editableUser> select() const;

        // Updates the user with this username. Returns rows changed (0 if not found),
        // or -1.
        int update(const std::string& type, const std::string& username,
            const std::string& password);

        // Deletes a user. Returns rows removed (0 if id not found), or -1.
        // Named remove because delete is a C++ keyword.
        int remove(int id);

        // Returns the user with this id (id is -1 if not found).
        editableUser returnUser(int id) const;

    private:
        MYSQL* conn;
};

#endif /* USERCRUD_H */
