#pragma once
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Contract.inl"
#include "GameCore/AI/Control/Handle.inl"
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
