#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
namespace GameCore::Diplomacy::Action {
inline void SetAllied::Process() {}
}
namespace GameCore::Diplomacy::Action {
inline SetAllied::SetAllied(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
