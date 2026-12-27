#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GreatWork.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2977590
GreatWork::GreatWork()
    : m_eType(static_cast<GameCore::GreatWorkTypes>(-1)),
      m_ePlayer(static_cast<GameCore::PlayerTypes>(-1)),
      m_iTurnCreated(-1),
      m_szGreatPersonName() {}

// Linux XP2 RVA 0x29775b0
GreatWork::GreatWork(GameCore::GreatWorkTypes eType,
                     GameCore::PlayerTypes ePlayer,
                     ::String::Basic szGreatPersonName)
    : m_eType(eType),
      m_ePlayer(ePlayer),
      m_iTurnCreated(-1),
      m_szGreatPersonName(szGreatPersonName) {
    m_iTurnCreated = Context::Globals::GetGame()->GetCurrentGameTurn();
}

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
