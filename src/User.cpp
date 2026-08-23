#include "codebot/User.h"

#include <utility>

namespace codebot {

User::User(std::string userID, std::string name)
    : userID_(std::move(userID)), name_(std::move(name)) {}

}  // namespace codebot
