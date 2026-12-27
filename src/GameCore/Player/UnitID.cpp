#include "GameCore/Player/UnitID.hpp"
#include "au/GameCore/Player/UnitID.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2d48240
void UnitID::Set(const GameCore::Player::ComponentID & source) {
    m_eOwner = static_cast<int16>(source.GetOwner());
    m_nID = source.GetID();
}

} // namespace GameCore::Player
