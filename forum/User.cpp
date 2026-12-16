#include "User.h"

#include <iostream>
#include <utility>

User::User(std::string nick, int age) : nick_(std::move(nick)), age_(age) {}

const std::string& User::nick() const { return nick_; }

int User::age() const { return age_; }

void User::notify(const std::string& message) const {
    std::cout << "    -> " << nick_ << ": " << message << '\n';
}
