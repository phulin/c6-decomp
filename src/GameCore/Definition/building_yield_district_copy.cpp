#include "GameCore/Definition/building_yield_district_copy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee8f0
void Building_YieldDistrictCopy::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ee910
void Building_YieldDistrictCopy::SetNewYieldType(const char* newYieldType) {
    m_NewYieldType = newYieldType ? newYieldType : "";
}

// Linux XP2 RVA 0x21ee930
void Building_YieldDistrictCopy::SetOldYieldType(const char* oldYieldType) {
    m_OldYieldType = oldYieldType ? oldYieldType : "";
}

// Linux XP2 RVA 0x2227fa0
Building_YieldDistrictCopy::Building_YieldDistrictCopy() = default;

// Linux XP2 RVA 0x22797c0
// Linux XP2 RVA 0x2279800
Building_YieldDistrictCopy::~Building_YieldDistrictCopy() = default;

// Linux XP2 RVA 0x231b0e0
void Building_YieldDistrictCopy::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
