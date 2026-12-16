#pragma once
#include <string>

class User {
public:
    User(std::string nick, int age);

    const std::string& nick() const;
    int age() const;

    // Called by a forum to show a (already formatted) message to this user.
    void notify(const std::string& message) const;

private:
    std::string nick_;
    int age_;
};
