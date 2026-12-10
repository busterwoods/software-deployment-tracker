/*
 * Software Tracker
 *
 * Model - a single user
 * trwoods, 11/18/2026
 */

#ifndef USER_H
#define USER_H

#include <string>

class user {
    public:
        user();
        user(const std::string&, const std::string&);
        user(const user&);
        user(user&&) noexcept;

        const std::string& getType() const& { return type; };
        const std::string& getUsername() const& { return username; };

    protected:
        std::string type;
        std::string username;
};
#endif /* USER_H */
