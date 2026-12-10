/*
 * Software Tracker
 *
 * Model - a single user
 * trwoods, 11/18/2026
 */

#include <string>

#include "user.h"

user::user() : type{"N/A"}, username{"N/A"}
{}
user::user(const std::string& type, const std::string& username) :
    type{type}, username{username}
{}
user::user(const user& other) : type{other.type}, username{other.username}
{}
user::user(user&& other) noexcept :
    type{std::exchange(other.type, "")}, username{std::exchange(other.username, "")}
{}
