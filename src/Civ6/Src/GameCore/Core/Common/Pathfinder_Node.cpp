#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "au/GameCore/Pathfinder/ResultNodeText.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "au/GameCore/Pathfinder/ResultNodeArray.cpp.h"

// Linux XP2 RVA 0x2a53910
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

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

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a53960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNodeArray & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
