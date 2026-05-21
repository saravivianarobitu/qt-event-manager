#pragma once
#include "Repository.h"
#include "UserList.h"
#include "EventValidator.h"
#include <vector>
#include <string>

class Service {
private:
    Repository adminRepository;
    UserList* userList;
    EventValidator validator;

    static int extractMonth(const std::string& dateTime);
    static void sortEventsChronologically(std::vector<Event>& events);
    static std::vector<Event>::const_iterator findInVector(const std::vector<Event>& events, const Event& event);

public:
    Service(const std::string& fileName, UserList* userList);

    void addEvent(const std::string& title, const std::string& description,
                  const std::string& dateTime, int numberOfPeople,
                  const std::string& link);

    void deleteEvent(const Event& event);
    void updateEvent(const Event& oldEvent, const Event& newEvent);
    
    std::vector<Event> getAllEventsSorted() const;
    std::vector<Event> getAllEventsShuffled() const;
    std::vector<Event> getAllEvents() const;
    std::vector<Event> getEventsByMonth(int month) const;

    void addEventToUserList(const Event& event);
    void deleteEventFromUserList(const Event& event);

    std::vector<Event> getUserEvents() const;
    void openUserList() const;
};