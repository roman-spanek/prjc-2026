#pragma once
#include <string>

// One stored forum message: when it was posted and what it says.
struct Message {
    std::string time;
    std::string text;
};
