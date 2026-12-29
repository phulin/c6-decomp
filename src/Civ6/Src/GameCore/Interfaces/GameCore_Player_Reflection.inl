#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
namespace GameCore::Player::Reflection {
inline Constants1::Constants1()
    : m_id(static_cast<decltype(m_id)>(-1)), m_team(static_cast<decltype(m_team)>(-1)), m_eCivilization(static_cast<decltype(m_eCivilization)>(-1)) {}
}
