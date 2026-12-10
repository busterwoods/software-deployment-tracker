/*
 * Software Tracker
 *
 * Model - A single software item
 * trwoods, 11/15/2026
 */
#ifndef SOFTITEM_H
#define SOFTITEM_H

#include <iterator>
#include <string>
#include <vector>

class softItem {
    public:
        softItem();
        explicit softItem(softItem&& other) noexcept;

        void               setID(int id) { this->id = id; };
        int                getID() const { return id; };
        void               setName(const std::string& name) { this->name = name; };
        const std::string& getName() const& { return name; };
        void               setVersion(int version) { this->version = version; };
        int                getVersion() const { return version; };
        void               setURL(const std::string& URL) { sourceURL = URL; };
        const std::string& getURL() const& { return sourceURL; };
        void setLicense(const std::string& license) { licenseType = license; };
        const std::string& getLicense() const& { return licenseType; };
        void setCategory(const std::string& category) { this->category = category; };
        const std::string& getCategory() const& { return category; };
        void addNote(const std::string& note) { notes.insert(notes.cend(), note); };
        std::vector<std::string>::iterator getNoteIterator() { return notes.begin(); };
        const std::string&                 getLastNote() const& { return notes.back(); };
        const std::vector<std::string>&    getNotes() const& { return notes; };
        const std::string& getFirstNote() const& { return notes.front(); };
        void               resetNotes() { notes.erase(notes.cbegin(), notes.cend()); };
        bool               areNoNotes() { return notes.empty(); }
        void               setStatus(bool status) { activeStatus = status; };
        bool               isActive() const { return activeStatus; };
        void setEditDate(const std::string& date) { lastEditedDate = date; };
        const std::string& getEditDate() const& { return lastEditedDate; }
        void setEditTime(const std::string& time) { lastEditedTime = time; };
        const std::string& getEditTime() const& { return lastEditedTime; }
        void setEditBuilder(const std::string& builder) { lastEditedBuilder = builder; };
        const std::string& getEditBuilder() const& { return lastEditedBuilder; };

    private:
        unsigned int             id;
        std::string              name;
        unsigned int             version;
        std::string              sourceURL;
        std::string              licenseType;
        std::string              category;
        std::vector<std::string> notes;
        bool                     activeStatus;
        std::string              lastEditedDate;
        std::string              lastEditedTime;
        std::string              lastEditedBuilder;
};

#endif /* SOFTITEM_H */
