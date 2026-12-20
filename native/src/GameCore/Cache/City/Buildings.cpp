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
    int count = 0;
    for (unsigned i = 0; i < m_kValues.m_aiBuildingLoc.size(); ++i)
        if (m_kValues.m_aiBuildingLoc[i] == plot) ++count;
    return count;
}

} // namespace GameCore::Cache::City
