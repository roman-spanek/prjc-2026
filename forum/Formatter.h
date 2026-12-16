#pragma once
#include <string>

#include "Message.h"

// Turns a stored message into the text shown to users.
// The default format is "[time] text". Derive from this class and
// override format() to give a forum its own look (e.g. a custom header).
class Formatter {
public:
    virtual ~Formatter();

    virtual std::string format(const Message& message) const;
};
