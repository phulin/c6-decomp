#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
namespace GameCore::AI {
inline TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    m_parent = ai;
}
}
