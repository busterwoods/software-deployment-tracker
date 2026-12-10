/*
 * Software Tracker
 *
 * model - A single software item
 * trwoods, 11/15/2026
 */

#include "softItem.h"
#include <utility>

softItem::softItem() :
    id{0}, name{"N/A"}, version{0}, sourceURL{"N/A"}, licenseType{"N/A"}, category{"N/A"},
    activeStatus{false}, lastEditedDate{"N/A"}, lastEditedTime{"N/A"},
    lastEditedBuilder{"N/A"}
{}

softItem::softItem(softItem&& other) noexcept :
    id{std::exchange(other.id, 0)}, name{std::exchange(other.name, "")},
    version{std::exchange(other.version, 0)},
    sourceURL{std::exchange(other.sourceURL, "")},
    licenseType{std::exchange(other.licenseType, "")},
    category{std::exchange(other.category, "")}, notes{std::move(other.notes)},
    activeStatus{std::exchange(other.activeStatus, false)},
    lastEditedDate{std::exchange(other.lastEditedDate, "")},
    lastEditedTime{std::exchange(other.lastEditedTime, "")},
    lastEditedBuilder{std::exchange(other.lastEditedBuilder, "")}
{
    other.notes.clear();
};
