#pragma once

#include "Libraries.hpp"

namespace Types {

struct ListNode {
    unsigned int uiNext;
    unsigned int uiPrev : 31;
    unsigned int bValid : 1;
};

} // namespace Types
