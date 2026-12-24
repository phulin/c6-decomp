#pragma once

#include "String/Details/BasicStringHeader.hpp"

namespace String::Details {

inline BasicStringHeader::BasicStringHeader() : uiAllocSize(0), uiLength(0) {}

const char* GetUniversalEmptyBasicString();

} // namespace String::Details
