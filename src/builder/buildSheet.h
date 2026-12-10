/*
 * Software Tracker
 *
 * Builder - build sheet and its list of software items
 * kaesti, 11/19/2026
 */

#ifndef BUILDSHEET_H
#define BUILDSHEET_H

#include "softItem.h"
#include <string>
#include <utility>
#include <vector>

class buildSheet {
    public:
        buildSheet();

        // Not sure if this is necessary, commented out for now
        // explicit buildSheet(buildSheet&& other) noexcept;

        void setID(int newId) { id = newId; }
        int  getID() const { return id; }
        void setCreatedDate(const std::string& newDate) { createdDate = newDate; }
        const std::string& getCreatedDate() const { return createdDate; }
        void setCreatedTime(const std::string& newTime) { createdTime = newTime; }
        const std::string& getCreatedTime() const { return createdTime; }
        void               addItem(softItem&& item) { items.push_back(std::move(item)); }
        const std::vector<softItem>& getItems() const { return items; }

    private:
        int                   id;
        std::string           createdDate;
        std::string           createdTime;
        std::vector<softItem> items;
};

#endif // BUILDSHEET_H
