#pragma once
#include "GameCore/AI/Trade/Player.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::AI::Trade {
inline AutoVariableString Player::toString() const {
    AutoVariableString text("");
    return text;
}
}
namespace GameCore::AI::Trade {
inline Player::~Player() = default;
}
