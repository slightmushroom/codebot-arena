#pragma once

#include <string>

namespace codebot {

class User {
public:
    User(std::string userID, std::string name);

    const std::string& userID() const { return userID_; }
    const std::string& name() const { return name_; }

private:
    std::string userID_;
    std::string name_;
};

}  // namespace codebot
