#include "GameCore/Definition/building_build_charge_production.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eda60
void Building_BuildChargeProduction::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21eda80
void Building_BuildChargeProduction::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x2226eb0
Building_BuildChargeProduction::Building_BuildChargeProduction() = default;

// Linux XP2 RVA 0x22794a0
// Linux XP2 RVA 0x22794d0
Building_BuildChargeProduction::~Building_BuildChargeProduction() = default;

// Linux XP2 RVA 0x231aff0
void Building_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
