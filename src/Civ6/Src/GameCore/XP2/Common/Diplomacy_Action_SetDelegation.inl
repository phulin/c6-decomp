#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
namespace GameCore::Diplomacy::Action {
inline SetDelegation::SetDelegation(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
