#include "GameCore/Definition/building_citizen_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edb80
void Building_CitizenYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21edbc0
void Building_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2226f30
Building_CitizenYieldChange::Building_CitizenYieldChange() = default;

// Linux XP2 RVA 0x22794f0
// Linux XP2 RVA 0x2279520
Building_CitizenYieldChange::~Building_CitizenYieldChange() = default;

// Linux XP2 RVA 0x231b000
void Building_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
