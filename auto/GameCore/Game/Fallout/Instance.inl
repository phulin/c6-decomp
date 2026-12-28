#pragma once
#include "GameCore/Game/Fallout/Instance.hpp"
namespace GameCore::Game::Fallout {
inline Instance::Instance() : iTurnsRemaining(0), bPreventWork(true) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Game::Fallout {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("iTurnsRemaining=%i, bPreventWork=%i", iTurnsRemaining, bPreventWork);
    return text;
}
}
