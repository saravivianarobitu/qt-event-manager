#include "EventValidator.h"
#include "Exceptions.h"

void EventValidator::validate(const Event& event) {
    std::string errors;

    if (event.getTitle().empty()) {
        errors += "Title can't be empty!\n";
    }
    if (event.getDescription().empty()) {
        errors += "Description can't be empty!\n";
    }
    if (event.getDateTime().empty()) {
        errors += "Date and time can't be empty!\n";
    }
    if (event.getNumberOfPeople() < 0) {
        errors += "Number of people can't be negative!\n";
    }
    if (event.getLink().empty()) {
        errors += "Link can't be empty!\n";
    }

    if (!errors.empty()) {
        throw ValidationException(errors);
    }
}