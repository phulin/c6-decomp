#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include <cstring>
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/City/Buildings.hpp"
#include "Localization/String.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270dcd0
Buildings::Buildings(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x270dce0
void Buildings::Initialize(const GameCore::City::Buildings * city, bool) {
    Update(city, false, false);
}

// Linux XP2 RVA 0x270dcf0
void Buildings::Update(const GameCore::City::Buildings * city, bool, bool syncCheck) {
    if (syncCheck) Check(city, m_kValues);
    Fill(city, m_kValues);
}

// Linux XP2 RVA 0x270dd20
void Buildings::Check(const GameCore::City::Buildings * city, const GameCore::Cache::City::Buildings::Values &) {
    Values scratch;
    Fill(city, scratch);
}

// Linux XP2 RVA 0x270de40
GameCore::Cache::City::Instance * Buildings::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x270ded0
int Buildings::GetNumBuildingsAtLocation(int plot) const {
    auto it = m_kValues.m_aiBuildingLoc.begin();
    auto end = m_kValues.m_aiBuildingLoc.end();
    int count = 0;
    while (it != end) {
        if (*it == plot) ++count;
        ++it;
    }
    return count;
}

// Linux XP2 RVA 0x270df20
void Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::Cache::City::Buildings::BuildingTypeArray & kBuildings) const {
    int index = 0;
    for (short location : m_kValues.m_aiBuildingLoc) {
        if (location == iPlotIndex) kBuildings.push_back(static_cast<BuildingTypes>(index));
        ++index;
    }
}

// Linux XP2 RVA 0x270dd70
void Buildings::Fill(const GameCore::City::Buildings * pkCityBuildings, GameCore::Cache::City::Buildings::Values & kValues) {
    const uint count = pkCityBuildings->m_aiBuildingLoc.size();
    kValues.m_aiBuildingLoc.resize(count);
    std::memcpy(kValues.m_aiBuildingLoc.data(), pkCityBuildings->m_aiBuildingLoc.data(), count * sizeof(short));
    kValues.m_abPillaged.resize(count);
    std::memcpy(kValues.m_abPillaged.data(), pkCityBuildings->m_abPillaged.data(), count);
}

// Linux XP2 RVA 0x270de50
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] >= 0 : false;
}

// Linux XP2 RVA 0x270de90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_aiBuildingLoc[iIndex] : -1;
}

// Linux XP2 RVA 0x270dfa0
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    return static_cast<unsigned int>(iIndex) < m_kValues.m_aiBuildingLoc.size() ? m_kValues.m_abPillaged[iIndex] : false;
}

} // namespace GameCore::Cache::City
