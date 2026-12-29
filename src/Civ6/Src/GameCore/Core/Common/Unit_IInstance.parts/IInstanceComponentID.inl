#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e82e0
inline GameCore::Player::UnitID IInstance::GetComponentID() const {
    return Player::UnitID(m_eOwner.get(), m_id.get());
}

} // namespace GameCore::Unit
