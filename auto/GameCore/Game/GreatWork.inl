#pragma once
#include "GameCore/Game/GreatWork.hpp"
namespace GameCore::Game {
inline GreatWork::GreatWork()
    : m_eType(static_cast<GameCore::GreatWorkTypes>(-1)),
      m_ePlayer(static_cast<GameCore::PlayerTypes>(-1)),
      m_iTurnCreated(-1),
      m_szGreatPersonName() {}
}
