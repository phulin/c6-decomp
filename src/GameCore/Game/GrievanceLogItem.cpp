#include "AutoVariableString.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "au/GameCore/Game/GrievanceLogItem.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2988a30
AutoVariableString GrievanceLogItem::toString() const {
    AutoVariableString text;
    text.sprintf("m_eTarget=%i, m_eInitiator=%i, m_iGameTurn=%i, m_iAmount=%i, m_szDescriptionKey=%s, m_szDescArgKey=%s",
        m_eTarget, m_eInitiator, m_iGameTurn, m_iAmount, m_szDescriptionKey.c_str(),
        m_szDescArgKey.c_str());
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29867e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GrievanceLogItem & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
