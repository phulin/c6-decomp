#pragma once
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetWarState::SetWarState(Types::Type eType)
    : Instance(eType), m_eWarType(WarTypes::NO_WAR), m_bIsJointWar(false) {}
}
