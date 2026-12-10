/*
 * PC Software Deployment Tracker
 *
 * Builder - Add, read, update, and delete build sheets
 * kaesti, 11/25/2026
 * dresti, 11/29/2026
 */

#ifndef BUILDCRUD_H
#define BUILDCRUD_H

#include <mysql/mysql.h>

#include <string>
#include <vector>

#include "buildSheet.h"
#include "itemCRUD.h"

class buildCRUD {
    public:
        buildCRUD();
        ~buildCRUD();
        buildCRUD(const buildCRUD&) = delete;
        buildCRUD& operator=(const buildCRUD&) = delete;

        // Adds a build sheet and its items and returns id or -1 on failure.
        // The items must already be in the database. The created time is set to now.
        int insert(const buildSheet& sheet);

        // Returns all build sheets
        std::vector<buildSheet> select() const;

        // Replaces the items of a build sheet. Returns 1 if updated, 0 if the
        // build sheet was not found, or -1 on failure
        int update(const buildSheet& sheet);

        // Deletes a build sheet (the software items stay), returns rows removed or -1
        int remove(int id);

        // Returns the build sheet with id or an empty one (id 0) if not found
        buildSheet returnSheet(int id) const;

    private:
        // Reads the build sheets that match the end of the command (WHERE, ORDER BY)
        std::vector<buildSheet> query(const std::string& tail) const;

        MYSQL*   conn;
        itemCRUD itemTable;
};

#endif // BUILDCRUD_H
