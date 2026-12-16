#include "Forum.h"

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::string currentTime() {
    const std::time_t now = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

}  // namespace

Forum::Forum(std::string name, std::unique_ptr<Formatter> formatter)
    : name_(std::move(name)), formatter_(std::move(formatter)) {
    if (!formatter_) {
        throw std::invalid_argument("formatter must not be null");
    }
}

const std::string& Forum::name() const { return name_; }

void Forum::addFilter(std::unique_ptr<Filter> filter) {
    if (!filter) {
        throw std::invalid_argument("filter must not be null");
    }
    filters_.push_back(std::move(filter));
}

void Forum::subscribe(const std::shared_ptr<User>& user) {
    if (!user) {
        throw std::invalid_argument("user must not be null");
    }
    if (std::find(users_.begin(), users_.end(), user) != users_.end()) {
        return;  // already subscribed
    }
    users_.push_back(user);
    // The formatter is applied each time a message is consumed, history included.
    for (const Message& message : history_) {
        user->notify(formatter_->format(message));
    }
}

bool Forum::publish(const std::string& text) {
    // Each filter gets the output of the previous one.
    std::string result = text;
    for (const auto& filter : filters_) {
        result = filter->filter(result);
    }
    if (result.empty()) {
        return false;  // filtered out
    }

    const Message message{currentTime(), result};
    history_.push_back(message);

    for (const auto& user : users_) {
        user->notify(formatter_->format(message));
    }
    return true;
}
