#pragma once
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}
inline void GameCore::Definition::District_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::District_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * District_BuildChargeProduction::GetDistrictType() const { return m_DistrictType.c_str(); }
}
namespace GameCore::Definition {
inline const char * District_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
inline District_BuildChargeProduction::~District_BuildChargeProduction() = default;
}
