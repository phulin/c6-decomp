#include "AutoVariableString.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "au/GameCore/Player/TargetCitySpyYieldPercent.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af5550
AutoVariableString TargetCitySpyYieldPercent::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iPercent=%i", m_eYieldType, m_iPercent);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TargetCitySpyYieldPercent & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
