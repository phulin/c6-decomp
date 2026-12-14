#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee7e0
void Building_YieldChangeBonusWithPower::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2227e20
Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower() = default;

// Linux XP2 RVA 0x2279770
// Linux XP2 RVA 0x22797a0
Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() = default;

// Linux XP2 RVA 0x231b0d0
void Building_YieldChangeBonusWithPower::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
