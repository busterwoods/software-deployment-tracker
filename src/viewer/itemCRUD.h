/*
 * PC Software Deployment Tracker
 *
 * Viewer - Add, read, update, and delete software items
 * dresti, 11/19/2026
 */
#ifndef ITEMCRUD_H
#define ITEMCRUD_H

#include <string>
#include <vector>

#include <mysql/mysql.h>

#include "softItem.h"

class itemCRUD {
    public:
        // Opens the database connection (login info comes from ~/.tracker.cnf).
        itemCRUD();
        ~itemCRUD();
        itemCRUD(const itemCRUD&) = delete;
        itemCRUD& operator=(const itemCRUD&) = delete;

        // Adds an item. The category must already exist. The edit date and time are
        // set to now. Returns the new id, or -1 on failure.
        int insert(const softItem& item);

        // Returns all items.
        std::vector<softItem> select() const;

        // Returns all items, sorted by the given column name (name, version, category,
        // license_type, or last_edited). Any other name sorts by name.
        std::vector<softItem> selectSorted(const std::string& column) const;

        // Updates an item. Returns rows changed (0 if id not found), or -1.
        int update(const softItem& item);

        // Deletes an item. Returns rows removed (0 if id not found), or -1.
        // Named remove because delete is a C++ keyword.
        int remove(int id);

        // Returns the item with this id (id is 0 if not found).
        softItem returnItem(int id) const;

    private:
        // Runs a query that returns items.
        std::vector<softItem> query(const std::string& sql) const;

        MYSQL* conn;
};

#endif /* ITEMCRUD_H */
