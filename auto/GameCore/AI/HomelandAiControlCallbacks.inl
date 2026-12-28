#pragma once
#include "GameCore/AI/HomelandAiControlCallbacks.hpp"
#include "GameCore/AI/Homeland.hpp"
namespace GameCore::AI {
inline HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai)
    : m_parent(ai) {}
}
