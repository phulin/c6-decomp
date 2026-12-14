#include "GameCore/Definition/building_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee650
void Building_YieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee690
void Building_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2227ca0
Building_YieldChange::Building_YieldChange() = default;

// Linux XP2 RVA 0x2279720
// Linux XP2 RVA 0x2279750
Building_YieldChange::~Building_YieldChange() = default;

// Linux XP2 RVA 0x231b0c0
void Building_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
