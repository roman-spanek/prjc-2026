#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Filter.h"
#include "Formatter.h"
#include "Message.h"
#include "User.h"

class Forum {
public:
    // The forum owns its formatter (unique_ptr = single owner).
    Forum(std::string name, std::unique_ptr<Formatter> formatter);

    const std::string& name() const;

    // The forum owns its filters too. They run in the order they were added.
    void addFilter(std::unique_ptr<Filter> filter);

    // Users are shared with the rest of the program (and with other forums),
    // so the forum keeps a shared_ptr to each of them.
    void subscribe(const std::shared_ptr<User>& user);

    // Runs the text through all filters. If the result is empty the message is
    // dropped (not stored, nobody is notified) and false is returned.
    // Otherwise it is stored in the history and every subscriber is notified.
    bool publish(const std::string& text);

private:
    std::string name_;
    std::unique_ptr<Formatter> formatter_;
    std::vector<std::unique_ptr<Filter>> filters_;
    std::vector<std::shared_ptr<User>> users_;
    std::vector<Message> history_;
};
