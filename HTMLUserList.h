#pragma once
#include "UserList.h"

class HTMLUserList : public UserList {
public:
    explicit HTMLUserList(const std::string& fileName);
    void saveToFile() const override;
    void openInApplication() const override;
};