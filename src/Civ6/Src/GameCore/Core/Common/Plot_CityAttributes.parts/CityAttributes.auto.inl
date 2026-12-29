#pragma once
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Map {
inline bool Plot::CityAttributes::IsValid() const {
    return m_kValues.m_ePlayer != -1;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetPlayer(GameCore::PlayerTypes ePlayer) {
    m_kValues.m_ePlayer = static_cast<PackedPlayerType>(ePlayer);
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetDistrict(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idDistrict = idValue;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetOwningCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idOwningCity = idValue;
}
}
namespace GameCore::Map {
inline uint32 Plot::CityAttributes::GetPlotYieldEffect() const {
    return m_kValues.m_uiPlotYieldEffect;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetPlotYieldEffect(uint32 uiPlotYieldEffect) {
    m_kValues.m_uiPlotYieldEffect = uiPlotYieldEffect;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetWonderType(GameCore::BuildingTypes eBuilding) {
    m_kValues.m_eWonderType = static_cast<PackedBuildingType>(eBuilding);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::CityID CityAttributes::GetOwningCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idOwningCity);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::CityID CityAttributes::GetWorkingCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idWorkingCity);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::DistrictID CityAttributes::GetDistrict() const {
    return GameCore::Player::DistrictID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idDistrict);
}
}
namespace GameCore::Map::Plot {
inline void CityAttributes::SetOwningCity(const GameCore::Player::ComponentID& kID) {
    SetPlayer(kID.GetPlayer());
    m_kValues.m_idOwningCity = kID.GetID();
}
}
namespace GameCore::Map {
inline GameCore::DomainMask Plot::CityAttributes::GetDomainMask(GameCore::DomainTypes eDomain) const {
    switch (eDomain) {
        case GameCore::DomainTypes::DOMAIN_SEA: return GameCore::DomainMask::DOMAIN_MASK_SEA;
        case GameCore::DomainTypes::DOMAIN_AIR: return GameCore::DomainMask::DOMAIN_MASK_AIR;
        case GameCore::DomainTypes::DOMAIN_LAND: return GameCore::DomainMask::DOMAIN_MASK_LAND;
        case GameCore::DomainTypes::DOMAIN_IMMOBILE: return GameCore::DomainMask::DOMAIN_MASK_IMMOBILE;
        case GameCore::DomainTypes::DOMAIN_HOVER: return GameCore::DomainMask::DOMAIN_MASK_HOVER;
        default: return GameCore::DomainMask::DOMAIN_MASK_IMMOBILE;
    }
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetDomainValid(GameCore::DomainTypes eDomain, bool bValid) {
    SetDomainValid(GetDomainMask(eDomain), bValid);
}
}
