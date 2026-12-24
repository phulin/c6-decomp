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

} // namespace GameCore::Game
