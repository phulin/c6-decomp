#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Action {
inline SetWarState::SetWarState(Types::Type eType)
    : Instance(eType), m_eWarType(WarTypes::NO_WAR), m_bIsJointWar(false) {}
}
