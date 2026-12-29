#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
namespace GameEffects::Objects {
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
