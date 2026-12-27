#include "AutoVariableString.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "au/GameCore/Player/CounterSpyYieldAward.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af54f0
AutoVariableString CounterSpyYieldAward::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iAmount=%i, m_iPerXLevel=%i",
        m_eYieldType, m_iAmount, m_iPerXLevel);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3e30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CounterSpyYieldAward & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
