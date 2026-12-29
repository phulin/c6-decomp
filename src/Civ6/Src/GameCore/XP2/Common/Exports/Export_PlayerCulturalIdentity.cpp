#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.parts/PlayerCulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d890
void PlayerCulturalIdentity::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8d830
void * PlayerCulturalIdentity::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e1b0
unsigned int PlayerCulturalIdentity::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

PlayerCulturalIdentity::PlayerCulturalIdentity(const GameCore::Player::Instance & player) : m_uiRefCount(1), m_Player(player) {}

float PlayerCulturalIdentity::GetAverageIdentityPerTurn() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinIdentityPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxIdentityPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateIdentityPerTurn(player);
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
}

float PlayerCulturalIdentity::GetAverageLoyalty() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().GetLoyalty();
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinLoyalty() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().GetLoyalty();
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxLoyalty() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().GetLoyalty();
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
}

float PlayerCulturalIdentity::GetAverageLoyaltyPerTurn() const {
    FixedPointT<8u> total(0);
    int count = 0;
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        total += city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        ++count;
    }
    if (count == 0) return 0.0f;
    return (total / FixedPointT<8u>(count)).AsFloat();
}

int PlayerCulturalIdentity::GetMinLoyaltyPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        value = value == FixedPointT<8u>(0) ? current : Platform::Min(value, current);
    }
    return value.AsInt();
}

int PlayerCulturalIdentity::GetMaxLoyaltyPerTurn() const {
    FixedPointT<8u> value(0);
    const auto player = m_Player.GetID();
    for (const auto & city : m_Player.GetCities()) {
        const auto current = city.GetCulturalIdentity().CalculateLoyaltyPerTurn();
        value = value == FixedPointT<8u>(0) ? current : Platform::Max(value, current);
    }
    return value.AsInt();
}

} // namespace GameCore::Exports
