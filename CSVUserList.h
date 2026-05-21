#pragma once
#include "UserList.h"

class CSVUserList : public UserList {
public:
    explicit CSVUserList(const std::string& fileName);
    void saveToFile() const override;
    void openInApplication() const override;
};