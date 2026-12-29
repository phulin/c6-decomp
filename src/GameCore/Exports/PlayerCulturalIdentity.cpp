#include "auto/GameCore/Exports/PlayerCulturalIdentity.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Functions.hpp"
#include "auto/GameCore/Player/Cities.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/City/Instance.inl"
#include "auto/GameCore/City/CulturalIdentity.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IPlayerCulturalIdentity1.hpp"
#include "GameCore/Exports/PlayerCulturalIdentity.hpp"

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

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
