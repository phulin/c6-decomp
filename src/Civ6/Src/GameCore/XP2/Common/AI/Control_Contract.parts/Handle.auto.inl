#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
namespace GameCore::AI::Control {
inline GameCore::AI::Control::Contract * Handle::operator->() {
    return get();
}
}
namespace GameCore::AI::Control {
inline const GameCore::AI::Control::Contract * Handle::operator->() const {
    return get();
}
}
