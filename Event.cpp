#include "Event.h"
#include <sstream>
#include <vector>

Event::Event() : title(""), description(""), dateTime(""), numberOfPeople(0), link("") {}

Event::Event(const std::string& title, const std::string& description,
             const std::string& dateTime, int numberOfPeople,
             const std::string& link)
    : title(title), description(description), dateTime(dateTime),
      numberOfPeople(numberOfPeople), link(link) {}

std::string Event::getTitle() const { return title; }
std::string Event::getDescription() const { return description; }
std::string Event::getDateTime() const { return dateTime; }
int Event::getNumberOfPeople() const { return numberOfPeople; }
std::string Event::getLink() const { return link; }

void Event::setTitle(const std::string& newTitle) { title = newTitle; }
void Event::setDescription(const std::string& newDescription) { description = newDescription; }
void Event::setDateTime(const std::string& newDateTime) { dateTime = newDateTime; }
void Event::setNumberOfPeople(int newNumberOfPeople) { numberOfPeople = newNumberOfPeople; }
void Event::setLink(const std::string& newLink) { link = newLink; }

bool Event::operator==(const Event& other) const {
    return title == other.title && dateTime == other.dateTime;
}

std::ostream& operator<<(std::ostream& out, const Event& event) {
    out << event.title << ';'
        << event.description << ';'
        << event.dateTime << ';'
        << event.numberOfPeople << ';'
        << event.link;
    return out;
}

std::istream& operator>>(std::istream& in, Event& event) {
    std::string line;
    std::getline(in, line);

    if (line.empty()) {
        return in;
    }

    std::stringstream stream(line);
    std::vector<std::string> fields;
    std::string field;

    while (std::getline(stream, field, ';')) {
        fields.push_back(field);
    }

    if (fields.size() != 5) {
        in.setstate(std::ios::failbit);
        return in;
    }

    event.title = fields[0];
    event.description = fields[1];
    event.dateTime = fields[2];
    event.numberOfPeople = std::stoi(fields[3]);
    event.link = fields[4];
    return in;
}
