#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Player/CityID.hpp"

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
