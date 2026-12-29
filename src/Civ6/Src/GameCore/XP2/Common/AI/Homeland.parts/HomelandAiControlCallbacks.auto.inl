#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
namespace GameCore::AI {
inline HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai)
    : m_parent(ai) {}
}
