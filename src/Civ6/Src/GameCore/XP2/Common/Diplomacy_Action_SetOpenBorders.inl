#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
namespace GameCore::Diplomacy::Action {
inline SetOpenBorders::SetOpenBorders(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
