#include "Filter.h"

Filter::~Filter() = default;

std::string Filter::filter(const std::string& text) const { return text; }
