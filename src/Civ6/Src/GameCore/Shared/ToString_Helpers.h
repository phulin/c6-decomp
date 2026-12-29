#pragma once

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x2ba0110
template<class A, class B>
AutoVariableString& operator<<(AutoVariableString& saveTo, const std::pair<A, B>& readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo << readFrom.first;
    saveTo << readFrom.second;
    return saveTo;
}
