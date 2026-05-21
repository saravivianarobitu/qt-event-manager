#include "Service.h"
#include <algorithm>
#include <random>

Service::Service(const std::string& fileName, UserList* userList)
    : adminRepository(fileName), userList(userList) {}

void Service::addEvent(const std::string& title, const std::string& description,
                       const std::string& dateTime, int numberOfPeople,
                       const std::string& link) {
    Event e(title, description, dateTime, numberOfPeople, link);
    validator.validate(e);
    adminRepository.addEvent(e);
}

void Service::deleteEvent(const Event& event) {
    adminRepository.deleteEvent(event);
}

void Service::updateEvent(const Event& oldEvent, const Event& newEvent) {
    validator.validate(newEvent);
    adminRepository.updateEvent(oldEvent, newEvent);
}

std::vector<Event> Service::getAllEvents() const {
    return adminRepository.getAllEvents();
}

std::vector<Event> Service::getEventsByMonth(int month) const {
    std::vector<Event> events = adminRepository.getAllEvents();

    if (month == 0) return events;

    std::vector<Event> filtered;

    std::copy_if(events.begin(), events.end(), std::back_inserter(filtered),
        [month](const Event& e) {
            return std::stoi(e.getDateTime().substr(5, 2)) == month;
        });

    return filtered;
}

void Service::addEventToUserList(const Event& event) {
    userList->addEvent(event);

    Event updated = event;
    updated.setNumberOfPeople(event.getNumberOfPeople() + 1);

    adminRepository.updateEvent(event, updated);
}

void Service::deleteEventFromUserList(const Event& event) {
    userList->deleteEvent(event);

    Event updated = event;
    updated.setNumberOfPeople(event.getNumberOfPeople() - 1);

    adminRepository.updateEvent(event, updated);
}

std::vector<Event> Service::getUserEvents() const {
    return userList->getAllEvents();
}

void Service::openUserList() const {
    userList->openInApplication();
}

//ADDITIONAL REQUIEREMENT
std::vector<Event> Service::getAllEventsSorted() const {
    std::vector<Event> events = adminRepository.getAllEvents();

    std::sort(events.begin(), events.end(),
        [](const Event& e1, const Event& e2) {
            return e1.getTitle() < e2.getTitle();
        });

    return events;
}

std::vector<Event> Service::getAllEventsShuffled() const {
    std::vector<Event> events = adminRepository.getAllEvents();

    std::random_device rd;
    std::mt19937 generator(rd());

    std::shuffle(events.begin(), events.end(), generator);

    return events;
}