/*
 * Software Tracker
 *
 * Model - a single editable user
 * trwoods, 11/18/2026
 */

#ifndef EDITABLEUSER_H
#define EDITABLEUSER_H

#include "user.h"
#include <string>

class editableUser : public user {
    public:
        editableUser();
        editableUser(const std::string&, const std::string&, int, const std::string&);
        editableUser(const editableUser&);
        editableUser(editableUser&&) noexcept;

        void setType(const std::string& type) { this->type = type; }
        void setUsername(const std::string& username) { this->username = username; }
        void setID(int id) { this->id = id; }
        int  getID() { return id; }
        void setPassword(const std::string& password) { this->password = password; }
        const std::string& getPassword() { return password; }

    private:
        int         id;
        std::string password;
};

#endif /* EDITABLEUSER_H*/
