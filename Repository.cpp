#include "Repository.h"
#include "Exceptions.h"
#include <algorithm>
#include <fstream>

Repository::Repository(const std::string& fileName) : fileName(fileName) {
    if (!fileName.empty()) {
        loadFromFile();
    }
}

std::vector<Event>::iterator Repository::findIterator(const Event& event) {
    return std::find(events.begin(), events.end(), event);
}

std::vector<Event>::const_iterator Repository::findIterator(const Event& event) const {
    return std::find(events.begin(), events.end(), event);
}

void Repository::loadFromFile() {
    events.clear();

    std::ifstream fin(fileName);
    if (!fin.is_open()) {
        return;
    }

    Event event;
    while (fin >> event) {
        events.push_back(event);
    }
}

void Repository::saveToFile() const {
    if (fileName.empty()) {
        return;
    }

    std::ofstream fout(fileName);
    if (!fout.is_open()) {
        throw RepositoryException("Could not save repository file!\n");
    }

    for (const auto& event : events) {
        fout << event << '\n';
    }
}

void Repository::addEvent(const Event& event) {
    if (exists(event)) {
        throw RepositoryException("Event already exists!\n");
    }

    events.push_back(event);
    saveToFile();
}

void Repository::deleteEvent(const Event& event) {
    auto position = findIterator(event);
    if (position == events.end()) {
        throw RepositoryException("Event not found!\n");
    }

    events.erase(position);
    saveToFile();
}

void Repository::updateEvent(const Event& oldEvent, const Event& newEvent) {
    auto oldPosition = findIterator(oldEvent);
    if (oldPosition == events.end()) {
        throw RepositoryException("Event not found!\n");
    }

    auto newPosition = findIterator(newEvent);
    if (!(oldEvent == newEvent) && newPosition != events.end()) {
        throw RepositoryException("Another event with the same title and date already exists!\n");
    }

    *oldPosition = newEvent;
    saveToFile();
}

int Repository::getSize() const {
    return static_cast<int>(events.size());
}

std::vector<Event> Repository::getAllEvents() const {
    return events;
}

bool Repository::exists(const Event& event) const {
    return findIterator(event) != events.end();
}