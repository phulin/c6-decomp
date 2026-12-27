#include "AutoVariableString.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Player/OffMapSpy.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af5340
AutoVariableString OffMapSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iNameIndex=%i, m_iLevel=%i, m_iExperiencePoints=%i, m_iReturnTurn=%i, m_aiController=%i, m_iOldUnitID=%i",
        m_iNameIndex, m_iLevel, m_iExperiencePoints, m_iReturnTurn, m_aiController, m_iOldUnitID);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3d40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::OffMapSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
