#pragma once
#include <string>
#include <iostream>

class Event {
private:
    std::string title;
    std::string description;
    std::string dateTime;
    int numberOfPeople;
    std::string link;

public:
    Event();
    Event(const std::string& title, const std::string& description,
          const std::string& dateTime, int numberOfPeople,
          const std::string& link);

    std::string getTitle() const;
    std::string getDescription() const;
    std::string getDateTime() const;
    int getNumberOfPeople() const;
    std::string getLink() const;

    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDescription);
    void setDateTime(const std::string& newDateTime);
    void setNumberOfPeople(int newNumberOfPeople);
    void setLink(const std::string& newLink);

    bool operator==(const Event& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Event& event);
    friend std::istream& operator>>(std::istream& in, Event& event);
};
