#pragma once
#include "GameEffects/Objects/Game.hpp"
namespace GameEffects::Objects {
inline Game::~Game() = default;
}
namespace GameEffects::Objects {
inline Game::Game(GameEffects::GameSubType subType, int32_t subValue)
    : m_SubType(subType), m_SubValue(subValue) {}
}
namespace GameEffects::Objects {
inline int32_t Game::GetGameSubValue() const {
    return m_SubValue;
}
}
inline GameEffects::GameSubType GameEffects::Objects::Game::GetGameSubType() const { return m_SubType; }
