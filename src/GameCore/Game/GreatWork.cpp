#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "au/GameCore/Game/GreatWork.cpp.h"

namespace GameCore::Game {





// Linux XP2 RVA 0x2977600
AutoVariableString GreatWork::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_ePlayer = %i, m_iTurnCreated = %i, m_szGreatPersonName = %s",
        m_eType, m_ePlayer, m_iTurnCreated, m_szGreatPersonName.c_str());
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2979870
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatWork & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
