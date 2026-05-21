#pragma once
#include "Event.h"
#include <string>
#include <vector>

class Repository {
private:
    std::vector<Event> events;
    std::string fileName;

    std::vector<Event>::iterator findIterator(const Event& event);
    std::vector<Event>::const_iterator findIterator(const Event& event) const;
    void loadFromFile();
    void saveToFile() const;

public:
    explicit Repository(const std::string& fileName = "");

    void addEvent(const Event& event);
    void deleteEvent(const Event& event);
    void updateEvent(const Event& oldEvent, const Event& newEvent);

    int getSize() const;
    std::vector<Event> getAllEvents() const;
    bool exists(const Event& event) const;
};