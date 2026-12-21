#include "String/BasicT.inl"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2226f10
void GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2226f20
void GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}

// Linux XP2 RVA 0x22b11d0
void GameCore::Definition::Building_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2d7ef40
int32 GameCore::Definition::Building_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eda60
void Building_BuildChargeProduction::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21eda80
void Building_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}

// Linux XP2 RVA 0x231aff0
void Building_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2d7ef20
const char * Building_BuildChargeProduction::GetBuildingType() const { return m_BuildingType.c_str(); }

// Linux XP2 RVA 0x2d7ef30
const char * Building_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }

// Linux XP2 RVA 0x2226eb0
Building_BuildChargeProduction::Building_BuildChargeProduction() = default;

// Linux XP2 RVA 0x22794a0
// Linux XP2 RVA 0x22794d0
Building_BuildChargeProduction::~Building_BuildChargeProduction() = default;

} // namespace GameCore::Definition
