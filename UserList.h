#pragma once
#include "Event.h"
#include <string>
#include <vector>

class UserList {
protected:
    std::vector<Event> events;
    std::string fileName;

public:
    explicit UserList(const std::string& fileName);
    virtual ~UserList() = default;

    void addEvent(const Event& event);
    void deleteEvent(const Event& event);
    bool exists(const Event& event) const;
    std::vector<Event> getAllEvents() const;
    int getSize() const;

    virtual void saveToFile() const = 0;
    virtual void openInApplication() const = 0;
};