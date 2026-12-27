#include "AutoVariableString.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "au/GameCore/Player/DiplomaticYieldModifier.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab8da0
AutoVariableString DiplomaticYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eSource=%i, m_iTurnsActive=%i, m_eYieldType=%i, m_iYieldModifier=%i, m_bStackWithOtherDiploYieldModifiers=%i",
        m_eSource, m_iTurnsActive, m_eYieldType, m_iYieldModifier,
        m_bStackWithOtherDiploYieldModifiers);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
