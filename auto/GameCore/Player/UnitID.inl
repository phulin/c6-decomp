#pragma once
#include "GameCore/Player/UnitID.hpp"
namespace GameCore::Player {
inline UnitID::UnitID() {
    m_eType = UNIT;
}
}
namespace GameCore::Player {
inline void UnitID::Set(const GameCore::Player::ComponentID & source) {
    m_eOwner = static_cast<int16>(source.GetOwner());
    m_nID = source.GetID();
}
}
