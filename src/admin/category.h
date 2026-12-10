/*
 * PC Software Deployment Tracker
 *
 * Model - A single software category
 * dresti, 11/17/2026
 */
#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>

class category {
    public:
        category(int id, const std::string& name);

        int                getID() const;
        void               setID(int id);
        const std::string& getName() const;
        void               setName(const std::string& name);

    private:
        int         id_;
        std::string name_;
};

#endif /* CATEGORY_H */
