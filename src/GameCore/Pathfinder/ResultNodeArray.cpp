#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "au/GameCore/Pathfinder/ResultNodeArray.cpp.h"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a51d40
const ResultNode * ResultNodeArray::GetTurnDest(int iTurn) const {
    uint i = size();
    if (i == 0) return nullptr;

    uint index = i - 1;
    const ResultNode * current = &at(index);
    bool onTurn = current->m_iData2 == iTurn;
    while (index != 0) {
        --index;
        if (onTurn && at(index).m_iData2 > iTurn) return current;
        current = &at(index);
        onTurn = current->m_iData2 == iTurn;
    }
    return onTurn ? current : nullptr;
}

// Linux XP2 RVA 0x2a53a30
AutoVariableString ResultNodeArray::toString() const {
    AutoVariableString text;
    AutoVariable::toStringVec(text, *this);
    return text;
}

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a53960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNodeArray & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
