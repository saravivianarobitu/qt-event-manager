#include "UserList.h"
#include "Exceptions.h"
#include <algorithm>

UserList::UserList(const std::string& fileName) : fileName(fileName) {}

void UserList::addEvent(const Event& event) {
    if (exists(event)) {
        throw UserListException("Event is already in your list!\n");
    }

    events.push_back(event);
    saveToFile();
}

void UserList::deleteEvent(const Event& event) {
    auto position = std::find(events.begin(), events.end(), event);
    if (position == events.end()) {
        throw UserListException("Event was not found in your list!\n");
    }

    events.erase(position);
    saveToFile();
}

bool UserList::exists(const Event& event) const {
    return std::find(events.begin(), events.end(), event) != events.end();
}

std::vector<Event> UserList::getAllEvents() const {
    return events;
}

int UserList::getSize() const {
    return static_cast<int>(events.size());
}