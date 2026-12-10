/*
 * Software Tracker
 *
 * Model - a single editable user
 * trwoods, 11/18/2026
 */

#include "editableUser.h"
editableUser::editableUser() : user{}, id{-1}, password{"N/A"}
{}
editableUser::editableUser(const std::string& type, const std::string& username, int id,
    const std::string& password) : user{type, username}, id{id}, password{password}
{}
editableUser::editableUser(const editableUser& other) :
    user{other.type, other.username}, id{other.id}, password{other.password}
{}
editableUser::editableUser(editableUser&& other) noexcept :
    user{std::move(other)}, id{std::exchange(other.id, 0)},
    password{std::exchange(other.password, "")}
{}
