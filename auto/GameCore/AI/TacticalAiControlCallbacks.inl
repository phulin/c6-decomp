#pragma once
#include "GameCore/AI/TacticalAiControlCallbacks.hpp"
#include "GameCore/AI/Tactical.hpp"
namespace GameCore::AI {
inline TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    m_parent = ai;
}
}
