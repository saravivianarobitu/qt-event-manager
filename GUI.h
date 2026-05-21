#pragma once

#include "Service.h"
#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <vector>
#include <QRadioButton>

class GUI : public QWidget {
    Q_OBJECT

private:
    Service& service;

    QTableWidget* adminTable;
    QTableWidget* userTable;

    QLineEdit* titleEdit;
    QLineEdit* descriptionEdit;
    QLineEdit* dateTimeEdit;
    QSpinBox* peopleSpin;
    QLineEdit* linkEdit;

    QComboBox* monthCombo;
    QLabel* currentEventLabel;

    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* updateButton;
    QPushButton* nextButton;
    QPushButton* addToListButton;
    QPushButton* openLinkButton;
    QPushButton* removeFromListButton;
    QPushButton* openListButton;

    QRadioButton* sortedRadioButton;
    QRadioButton* shuffledRadioButton;

    std::vector<Event> currentEvents;
    int currentIndex;

    void buildGUI();
    void connectSignals();

    void populateAdminTable();
    void populateUserTable();

    Event getEventFromFields() const;
    Event getSelectedAdminEvent() const;
    Event getSelectedUserEvent() const;

    void showCurrentEvent();

public:
    explicit GUI(Service& service, QWidget* parent = nullptr);

private slots:
    void addEvent();
    void deleteEvent();
    void updateEvent();

    void filterByMonth();
    void nextEvent();
    void addCurrentEventToList();
    void openCurrentEventLink();

    void removeSelectedUserEvent();
    void openUserList();

    void loadSelectedAdminEvent();

    void changeRepositoryDisplayMode(); //additional requierement
};