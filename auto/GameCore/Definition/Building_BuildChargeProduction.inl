#pragma once
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}
inline void GameCore::Definition::Building_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Building_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Building_BuildChargeProduction::GetBuildingType() const { return m_BuildingType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Building_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
inline Building_BuildChargeProduction::~Building_BuildChargeProduction() = default;
}
