/*
 * PC Software Deployment Tracker
 *
 * Model - A single software category
 * dresti, 11/17/2026
 */
#include "category.h"

category::category(int id, const std::string& name) : id_(id), name_(name)
{}

int
category::getID() const
{
    return id_;
}

void
category::setID(int id)
{
    id_ = id;
}

const std::string&
category::getName() const
{
    return name_;
}

void
category::setName(const std::string& name)
{
    name_ = name;
}
