#pragma once
#include "GameCore/Player/Reflection/Constants1.hpp"
namespace GameCore::Player::Reflection {
inline Constants1::Constants1()
    : m_id(static_cast<decltype(m_id)>(-1)), m_team(static_cast<decltype(m_team)>(-1)), m_eCivilization(static_cast<decltype(m_eCivilization)>(-1)) {}
}
