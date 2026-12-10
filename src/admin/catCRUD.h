/*
 * PC Software Deployment Tracker
 *
 * Model - Add, read, rename, and delete categories
 * dresti, 11/17/2026
 */
#ifndef CATCRUD_H
#define CATCRUD_H

#include <string>
#include <vector>

#include <mysql/mysql.h>

#include "category.h"

class catCRUD {
    public:
        // Opens the database connection (login info comes from ~/.tracker.cnf).
        catCRUD();
        ~catCRUD();
        catCRUD(const catCRUD&) = delete;
        catCRUD& operator=(const catCRUD&) = delete;

        // Adds a category. Returns the new id, or -1 on failure.
        int insert(const std::string& name);

        // Returns all categories, sorted by name.
        std::vector<category> select() const;

        // Renames a category. Returns rows changed (0 if id not found), or -1.
        int update(int id, const std::string& name);

        // Deletes a category. Returns rows removed (0 if id not found), or -1.
        // Named remove because delete is a C++ keyword.
        int remove(int id);

        // Returns the category with this id (id is -1 if not found).
        category returnCat(int id) const;

    private:
        MYSQL* conn;
};

#endif /* CATCRUD_H */
