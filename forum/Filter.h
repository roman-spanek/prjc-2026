#pragma once
#include <string>

// Checks (and optionally changes) the text of a new post.
// The default filter lets everything through unchanged. Derive from this
// class and override filter() to build real filters.
//
// Contract: return the text to continue with, or an EMPTY string
// if the message must be dropped.
class Filter {
public:
    virtual ~Filter();

    virtual std::string filter(const std::string& text) const;
};
