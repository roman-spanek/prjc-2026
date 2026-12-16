#include "Formatter.h"

Formatter::~Formatter() = default;

std::string Formatter::format(const Message& message) const {
    return "[" + message.time + "] " + message.text;
}
