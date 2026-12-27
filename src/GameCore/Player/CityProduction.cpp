#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Cities.hpp"
#include "au/GameCore/Player/CityProduction.cpp.h"

namespace GameCore::Player {





// Linux XP2 RVA 0x2a5a650
bool Cities::IsCityProductionBanned(BuildingTypes eBuilding) const {
    const auto& entries = m_bannedBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eBuilding) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6a0
bool Cities::IsCityProductionBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistricts.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6f0
bool Cities::IsCityProductionBanned(ProjectTypes eProject) const {
    const auto& entries = m_bannedProjects.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eProject) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a7e0
bool Cities::IsDistrictBuildingBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistrictBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

} // namespace GameCore::Player
