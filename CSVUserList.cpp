#include "CSVUserList.h"
#include "Exceptions.h"
#include <cstdlib>
#include <fstream>

CSVUserList::CSVUserList(const std::string& fileName) : UserList(fileName) {
    saveToFile();
}

void CSVUserList::saveToFile() const {
    std::ofstream fout(fileName);
    if (!fout.is_open()) {
        throw UserListException("Could not save CSV file!\n");
    }

    for (const auto& event : events) {
        fout << event.getTitle() << ','
             << event.getDescription() << ','
             << event.getDateTime() << ','
             << event.getNumberOfPeople() << ','
             << event.getLink() << '\n';
    }
}

void CSVUserList::openInApplication() const {
#ifdef _WIN32
    std::string command = "notepad " + fileName;
#elif __APPLE__
    std::string command = "open " + fileName;
#else
    std::string command = "xdg-open " + fileName;
#endif
    std::system(command.c_str());
}