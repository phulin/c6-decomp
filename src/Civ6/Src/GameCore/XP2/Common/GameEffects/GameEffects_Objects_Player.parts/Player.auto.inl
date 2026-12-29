#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
namespace GameEffects::Objects {
}
inline GameEffects::PlayerSubType GameEffects::Objects::Player::GetPlayerSubType() const { return m_SubType; }
namespace GameEffects::Objects {
inline int32_t Player::GetPlayerSubValue() const {
    return m_SubValue;
}
}
