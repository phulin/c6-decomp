#pragma once
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/DistrictID.hpp"
namespace GameCore::Cache::District {
inline GameCore::DistrictTypes Instance::GetType() const {
    return m_kConstants.m_eDistrictType;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsComplete() const {
    return m_kVariants.m_bIsComplete;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsPillaged() const {
    return m_kVariants.m_bIsPillaged;
}
}
namespace GameCore::Cache::District {
inline uint Instance::GetID() const {
    return m_kConstants.m_id;
}
}
namespace GameCore::Cache::District {
inline GameCore::Player::CityID Instance::GetCityID() const {
    return {m_kVariants.m_eOwner, m_kVariants.m_iCityID};
}
}
namespace GameCore::Cache::District {
inline int Instance::GetExtraRegionalRange() const {
    return m_kVariants.m_iExtraRegionalRange;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetExtraRegionalEntertainment() const {
    return m_kVariants.m_iExtraRegionalEntertainment;
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsUnderSiege() const {
    return m_kVariants.m_bUnderSiege;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetX() const {
    return m_kConstants.m_kLocation.x;
}
}
namespace GameCore::Cache::District {
inline int Instance::GetY() const {
    return m_kConstants.m_kLocation.y;
}
}
namespace GameCore::Cache::District {
inline GameCore::PlotCoord Instance::GetLocation() const {
    return m_kConstants.m_kLocation;
}
}
namespace GameCore::Cache::District {
inline GameCore::Player::DistrictID Instance::GetComponentID() const {
    return GameCore::Player::DistrictID(m_kVariants.m_eOwner, m_kConstants.m_id);
}
}
namespace GameCore::Cache::District {
inline void Instance::Uninitialize() {
    m_kVariants.m_aChildUnits.clear();
}
}
namespace GameCore::Cache::District {
inline bool Instance::IsCityCenter() const {
    return m_kConstants.m_bIsCityCenter;
}
}
