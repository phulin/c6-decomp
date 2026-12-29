#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
