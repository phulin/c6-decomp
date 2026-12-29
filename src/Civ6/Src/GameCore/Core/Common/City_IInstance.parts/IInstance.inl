#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe2200
inline GameCore::Player::CityID IInstance::GetComponentID() const {
    return Player::CityID(m_eOwner.get(), m_id.get());
}

// Linux XP2 RVA 0x1fe2290
inline GameCore::PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

} // namespace GameCore::City
