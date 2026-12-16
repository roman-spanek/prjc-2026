#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>

#include "Filter.h"
#include "Forum.h"
#include "Formatter.h"
#include "User.h"

// ---- Example formatter: adds a header with the forum name ----
class HeaderFormatter : public Formatter {
public:
    explicit HeaderFormatter(std::string header) : header_(std::move(header)) {}

    std::string format(const Message& message) const override {
        return "[" + message.time + "] [" + header_ + "] " + message.text;
    }

private:
    std::string header_;
};

// ---- Example filters ----

// Drops messages longer than the limit.
class MaxLengthFilter : public Filter {
public:
    explicit MaxLengthFilter(std::size_t limit) : limit_(limit) {}

    std::string filter(const std::string& text) const override {
        if (text.size() > limit_) {
            return "";
        }
        return text;
    }

private:
    std::size_t limit_;
};

// ---- Demo ----

void post(Forum& forum, const std::string& text) {
    std::cout << "\nposting to " << forum.name() << ": \"" << text << "\"\n";
    if (!forum.publish(text)) {
        std::cout << "    (filtered out, nobody got it)\n";
    }
}

int main() {
    // Users are shared: main and the forums all hold a shared_ptr to them.
    auto alice = std::make_shared<User>("alice", 25);
    auto bob = std::make_shared<User>("bob", 17);
    auto carol = std::make_shared<User>("carol", 30);

    // Each forum owns its formatter and filters (unique_ptr).
    Forum programming("Programming", std::make_unique<HeaderFormatter>("Programming"));
    programming.addFilter(std::make_unique<MaxLengthFilter>(60));

    Forum leisure("Leisure", std::make_unique<Formatter>());

    std::cout << "=== Subscribing ===\n";
    programming.subscribe(alice);
    programming.subscribe(bob);
    leisure.subscribe(alice);

    std::cout << "\n=== Posts ===";
    post(programming, "Hello everyone!");
    post(programming, "   Does anyone know std::function?   ");
    post(programming, "You are an IDIOT.");
    post(programming, "This message is definitely much too long for this forum, sorry.");
    post(programming, "     ");
    post(leisure, "Anyone for hockey on Sunday?");

    std::cout << "\n=== New user gets the history ===\n";
    std::cout << "carol subscribes to Programming:\n";
    programming.subscribe(carol);

    return 0;
}
