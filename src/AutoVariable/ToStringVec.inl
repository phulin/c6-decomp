#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/PlayerTypes.hpp"

#include <EASTL/fixed_vector.h>

AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::PlayerTypes& readFrom);

namespace AutoVariable {

// Linux XP2 RVA 0x2a0daa0
template<class Container>
AutoVariableString& toStringVec(AutoVariableString& saveTo, const Container& readFrom) {
    saveTo += "{";
    for (auto it = readFrom.begin(); it != readFrom.end(); ++it) {
        if (it != readFrom.begin()) saveTo += AutoVariableString(", ");
        saveTo += "(";
        saveTo << *it;
        saveTo += ")";
    }
    saveTo += "}";
    return saveTo;
}

} // namespace AutoVariable

// Linux XP2 RVA 0x2a0d770
template<class T, size_t N, bool Overflow, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::fixed_vector<T, N, Overflow, A>& readFrom) {
    return AutoVariable::toStringVec(saveTo, readFrom);
}
