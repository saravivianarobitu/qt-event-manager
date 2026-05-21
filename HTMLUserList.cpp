#include "HTMLUserList.h"
#include "Exceptions.h"
#include <cstdlib>
#include <fstream>
#include <filesystem>

HTMLUserList::HTMLUserList(const std::string& fileName) : UserList(fileName) {
    saveToFile();
}

void HTMLUserList::saveToFile() const {
    std::ofstream fout(fileName);
    if (!fout.is_open()) {
        throw UserListException("Could not save HTML file!\n");
    }

    fout << "<!DOCTYPE html>\n<html>\n<head>\n<title>My Events</title>\n</head>\n<body>\n";
    fout << "<table border=\"1\">\n";
    fout << "<tr><th>Title</th><th>Description</th><th>Date and time</th><th>People</th><th>Link</th></tr>\n";

    for (const auto& event : events) {
        fout << "<tr>"
             << "<td>" << event.getTitle() << "</td>"
             << "<td>" << event.getDescription() << "</td>"
             << "<td>" << event.getDateTime() << "</td>"
             << "<td>" << event.getNumberOfPeople() << "</td>"
             << "<td><a href=\"" << event.getLink() << "\">Link</a></td>"
             << "</tr>\n";
    }

    fout << "</table>\n</body>\n</html>\n";
}

void HTMLUserList::openInApplication() const {
    std::filesystem::path absolutePath = std::filesystem::absolute(fileName);
    std::string path = absolutePath.string();

    for (char& c : path) {
        if (c == '\\') {
            c = '/';
        }
    }

    std::string command = "cmd /c start chrome \"file:///" + path + "\"";
    system(command.c_str());
}