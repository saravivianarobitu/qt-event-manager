#include "GUI.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <stdexcept>

GUI::GUI(Service& service, QWidget* parent)
    : QWidget(parent), service(service), currentIndex(0) {
    buildGUI();
    connectSignals();

    populateAdminTable();
    populateUserTable();

    currentEvents = service.getAllEvents();
    showCurrentEvent();
}

void GUI::buildGUI() {
    setWindowTitle("Life After School - Qt GUI");
    resize(1000, 700);

    auto* mainLayout = new QVBoxLayout(this);

    auto* titleLabel = new QLabel("Life After School");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    mainLayout->addWidget(titleLabel);

    mainLayout->addWidget(new QLabel("Administrator repository:"));

    //additional requierement
    auto* radioButtonsLayout = new QHBoxLayout();

    sortedRadioButton = new QRadioButton("Sorted");
    shuffledRadioButton = new QRadioButton("Shuffled");

    sortedRadioButton->setChecked(true);

    radioButtonsLayout->addWidget(sortedRadioButton);
    radioButtonsLayout->addWidget(shuffledRadioButton);

    mainLayout->addLayout(radioButtonsLayout);

    adminTable = new QTableWidget();
    adminTable->setColumnCount(5);
    adminTable->setHorizontalHeaderLabels(
        {"Title", "Description", "Date and Time", "People", "Link"}
    );
    adminTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    adminTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    adminTable->setSelectionMode(QAbstractItemView::SingleSelection);

    mainLayout->addWidget(adminTable);

    auto* formLayout = new QFormLayout();

    titleEdit = new QLineEdit();
    descriptionEdit = new QLineEdit();
    dateTimeEdit = new QLineEdit();

    peopleSpin = new QSpinBox();
    peopleSpin->setMinimum(0);
    peopleSpin->setMaximum(100000);

    linkEdit = new QLineEdit();

    formLayout->addRow("Title:", titleEdit);
    formLayout->addRow("Description:", descriptionEdit);
    formLayout->addRow("Date and time:", dateTimeEdit);
    formLayout->addRow("People:", peopleSpin);
    formLayout->addRow("Link:", linkEdit);

    mainLayout->addLayout(formLayout);

    auto* adminButtonsLayout = new QHBoxLayout();

    addButton = new QPushButton("Add event");
    deleteButton = new QPushButton("Delete selected event");
    updateButton = new QPushButton("Update selected event");

    adminButtonsLayout->addWidget(addButton);
    adminButtonsLayout->addWidget(deleteButton);
    adminButtonsLayout->addWidget(updateButton);

    mainLayout->addLayout(adminButtonsLayout);

    mainLayout->addWidget(new QLabel("User mode - one by one iteration:"));

    auto* userBrowseLayout = new QHBoxLayout();

    monthCombo = new QComboBox();
    monthCombo->addItem("All months", 0);

    for (int i = 1; i <= 12; i++) {
        monthCombo->addItem(QString::number(i), i);
    }

    nextButton = new QPushButton("Next event");
    addToListButton = new QPushButton("Add current event to my list");
    openLinkButton = new QPushButton("Open event link");

    userBrowseLayout->addWidget(new QLabel("Month:"));
    userBrowseLayout->addWidget(monthCombo);
    userBrowseLayout->addWidget(nextButton);
    userBrowseLayout->addWidget(addToListButton);
    userBrowseLayout->addWidget(openLinkButton);

    mainLayout->addLayout(userBrowseLayout);

    currentEventLabel = new QLabel();
    currentEventLabel->setStyleSheet("border: 1px solid gray; padding: 8px;");
    mainLayout->addWidget(currentEventLabel);

    mainLayout->addWidget(new QLabel("My event list:"));

    userTable = new QTableWidget();
    userTable->setColumnCount(5);
    userTable->setHorizontalHeaderLabels(
        {"Title", "Description", "Date and Time", "People", "Link"}
    );
    userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    userTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    userTable->setSelectionMode(QAbstractItemView::SingleSelection);

    mainLayout->addWidget(userTable);

    auto* userButtonsLayout = new QHBoxLayout();

    removeFromListButton = new QPushButton("Remove selected from my list");
    openListButton = new QPushButton("Open CSV/HTML list");

    userButtonsLayout->addWidget(removeFromListButton);
    userButtonsLayout->addWidget(openListButton);

    mainLayout->addLayout(userButtonsLayout);
}

void GUI::connectSignals() {
    QObject::connect(addButton, &QPushButton::clicked,
                     this, &GUI::addEvent);

    QObject::connect(deleteButton, &QPushButton::clicked,
                     this, &GUI::deleteEvent);

    QObject::connect(updateButton, &QPushButton::clicked,
                     this, &GUI::updateEvent);

    QObject::connect(monthCombo, &QComboBox::currentIndexChanged,
                     this, &GUI::filterByMonth);

    QObject::connect(nextButton, &QPushButton::clicked,
                     this, &GUI::nextEvent);

    QObject::connect(addToListButton, &QPushButton::clicked,
                     this, &GUI::addCurrentEventToList);

    QObject::connect(openLinkButton, &QPushButton::clicked,
                     this, &GUI::openCurrentEventLink);

    QObject::connect(removeFromListButton, &QPushButton::clicked,
                     this, &GUI::removeSelectedUserEvent);

    QObject::connect(openListButton, &QPushButton::clicked,
                     this, &GUI::openUserList);

    QObject::connect(adminTable, &QTableWidget::cellClicked,
                     this, &GUI::loadSelectedAdminEvent);
//additional requierement
    QObject::connect(sortedRadioButton, &QRadioButton::clicked,
                    this, &GUI::changeRepositoryDisplayMode);

    QObject::connect(shuffledRadioButton, &QRadioButton::clicked,
                    this, &GUI::changeRepositoryDisplayMode);
}

void GUI::populateAdminTable() {
    std::vector<Event> events;

    if (sortedRadioButton->isChecked()) {
        events = service.getAllEventsSorted();
    }
    else {
        events = service.getAllEventsShuffled();
    }

    adminTable->setRowCount(static_cast<int>(events.size()));

    for (int i = 0; i < static_cast<int>(events.size()); i++) {
        adminTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(events[i].getTitle())));
        adminTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(events[i].getDescription())));
        adminTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(events[i].getDateTime())));
        adminTable->setItem(i, 3, new QTableWidgetItem(QString::number(events[i].getNumberOfPeople())));
        adminTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(events[i].getLink())));
    }
}

void GUI::populateUserTable() {
    std::vector<Event> events = service.getUserEvents();

    userTable->setRowCount(static_cast<int>(events.size()));

    for (int i = 0; i < static_cast<int>(events.size()); i++) {
        userTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(events[i].getTitle())));
        userTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(events[i].getDescription())));
        userTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(events[i].getDateTime())));
        userTable->setItem(i, 3, new QTableWidgetItem(QString::number(events[i].getNumberOfPeople())));
        userTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(events[i].getLink())));
    }
}

Event GUI::getEventFromFields() const {
    return Event(
        titleEdit->text().toStdString(),
        descriptionEdit->text().toStdString(),
        dateTimeEdit->text().toStdString(),
        peopleSpin->value(),
        linkEdit->text().toStdString()
    );
}

Event GUI::getSelectedAdminEvent() const {
    int row = adminTable->currentRow();

    if (row < 0) {
        throw std::runtime_error("No admin event selected!");
    }

    return Event(
        adminTable->item(row, 0)->text().toStdString(),
        adminTable->item(row, 1)->text().toStdString(),
        adminTable->item(row, 2)->text().toStdString(),
        adminTable->item(row, 3)->text().toInt(),
        adminTable->item(row, 4)->text().toStdString()
    );
}

Event GUI::getSelectedUserEvent() const {
    int row = userTable->currentRow();

    if (row < 0) {
        throw std::runtime_error("No user event selected!");
    }

    return Event(
        userTable->item(row, 0)->text().toStdString(),
        userTable->item(row, 1)->text().toStdString(),
        userTable->item(row, 2)->text().toStdString(),
        userTable->item(row, 3)->text().toInt(),
        userTable->item(row, 4)->text().toStdString()
    );
}

void GUI::addEvent() {
    try {
        Event event = getEventFromFields();

        service.addEvent(
            event.getTitle(),
            event.getDescription(),
            event.getDateTime(),
            event.getNumberOfPeople(),
            event.getLink()
        );

        QMessageBox::information(this, "Success", "Event added successfully!");

        populateAdminTable();
        filterByMonth();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::deleteEvent() {
    try {
        Event event = getSelectedAdminEvent();

        service.deleteEvent(event);

        QMessageBox::information(this, "Success", "Event deleted successfully!");

        populateAdminTable();
        filterByMonth();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::updateEvent() {
    try {
        Event oldEvent = getSelectedAdminEvent();
        Event newEvent = getEventFromFields();

        service.updateEvent(oldEvent, newEvent);

        QMessageBox::information(this, "Success", "Event updated successfully!");

        populateAdminTable();
        filterByMonth();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::filterByMonth() {
    int month = monthCombo->currentData().toInt();

    currentEvents = service.getEventsByMonth(month);
    currentIndex = 0;

    showCurrentEvent();
}

void GUI::showCurrentEvent() {
    if (currentEvents.empty()) {
        currentEventLabel->setText("No events found.");
        return;
    }

    Event event = currentEvents[currentIndex];

    QString text =
        "Title: " + QString::fromStdString(event.getTitle()) + "\n" +
        "Description: " + QString::fromStdString(event.getDescription()) + "\n" +
        "Date and time: " + QString::fromStdString(event.getDateTime()) + "\n" +
        "People: " + QString::number(event.getNumberOfPeople()) + "\n" +
        "Link: " + QString::fromStdString(event.getLink());

    currentEventLabel->setText(text);
}

void GUI::nextEvent() {
    if (currentEvents.empty()) {
        return;
    }

    currentIndex = (currentIndex + 1) % static_cast<int>(currentEvents.size());

    showCurrentEvent();
}

void GUI::addCurrentEventToList() {
    try {
        if (currentEvents.empty()) {
            throw std::runtime_error("No current event!");
        }

        Event event = currentEvents[currentIndex];

        service.addEventToUserList(event);

        QMessageBox::information(this, "Success", "Event added to your list!");

        populateAdminTable();
        populateUserTable();
        filterByMonth();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::openCurrentEventLink() {
    if (currentEvents.empty()) {
        return;
    }

    Event event = currentEvents[currentIndex];

    QDesktopServices::openUrl(
        QUrl(QString::fromStdString(event.getLink()))
    );
}

void GUI::removeSelectedUserEvent() {
    try {
        Event event = getSelectedUserEvent();

        service.deleteEventFromUserList(event);

        QMessageBox::information(this, "Success", "Event removed from your list!");

        populateAdminTable();
        populateUserTable();
        filterByMonth();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::openUserList() {
    try {
        service.openUserList();
    }
    catch (const std::exception& exception) {
        QMessageBox::warning(this, "Error", exception.what());
    }
}

void GUI::loadSelectedAdminEvent() {
    try {
        Event event = getSelectedAdminEvent();

        titleEdit->setText(QString::fromStdString(event.getTitle()));
        descriptionEdit->setText(QString::fromStdString(event.getDescription()));
        dateTimeEdit->setText(QString::fromStdString(event.getDateTime()));
        peopleSpin->setValue(event.getNumberOfPeople());
        linkEdit->setText(QString::fromStdString(event.getLink()));
    }
    catch (...) {
    }
}

void GUI::changeRepositoryDisplayMode() {
    populateAdminTable();
}