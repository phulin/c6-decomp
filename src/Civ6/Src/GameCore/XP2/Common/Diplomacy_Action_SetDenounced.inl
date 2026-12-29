#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Action {
inline SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}
}
