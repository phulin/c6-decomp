#pragma once

#include "Libraries.hpp"

#include "uint32.hpp"

namespace String::Details {

struct BasicStringHeader {
    uint32 uiAllocSize;
    uint32 uiLength;
    BasicStringHeader();
};

} // namespace String::Details
