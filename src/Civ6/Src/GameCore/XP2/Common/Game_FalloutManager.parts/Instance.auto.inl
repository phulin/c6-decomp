#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
namespace GameCore::Game::Fallout {
inline Instance::Instance() : iTurnsRemaining(0), bPreventWork(true) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Fallout {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("iTurnsRemaining=%i, bPreventWork=%i", iTurnsRemaining, bPreventWork);
    return text;
}
}
