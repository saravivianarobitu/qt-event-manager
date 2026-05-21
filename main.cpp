#include "CSVUserList.h"
#include "HTMLUserList.h"
#include "Service.h"
#include "GUI.h"

#include <QApplication>
#include <QInputDialog>
#include <memory>

int main(int argc, char *argv[]) {

    QApplication app(argc, argv);

    QStringList options;
    options << "csv" << "html";

    bool ok;

    QString choice = QInputDialog::getItem(
        nullptr,
        "Choose file type",
        "File type:",
        options,
        0,
        false,
        &ok
    );

    if (!ok) {
        return 0;
    }

    std::unique_ptr<UserList> userList;

    if (choice == "csv") {
        userList = std::make_unique<CSVUserList>("userlist.csv");
    }
    else {
        userList = std::make_unique<HTMLUserList>("userlist.html");
    }

    Service service("events.txt", userList.get());

    GUI gui(service);
    gui.show();

    return app.exec();
}