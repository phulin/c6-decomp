#include "String/BasicT.inl"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22303f0
void GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230400
void GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    this->m_PercentProductionPerCharge = percentProductionPerCharge;
}

// Linux XP2 RVA 0x22c3650
void GameCore::Definition::District_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2d93740
int32 GameCore::Definition::District_BuildChargeProduction::GetPercentProductionPerCharge() const {
    return m_PercentProductionPerCharge;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5570
void District_BuildChargeProduction::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5590
void District_BuildChargeProduction::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}

// Linux XP2 RVA 0x231ba90
void District_BuildChargeProduction::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2d93720
const char * District_BuildChargeProduction::GetDistrictType() const { return m_DistrictType.c_str(); }

// Linux XP2 RVA 0x2d93730
const char * District_BuildChargeProduction::GetUnitType() const { return m_UnitType.c_str(); }

// Linux XP2 RVA 0x2230390
District_BuildChargeProduction::District_BuildChargeProduction() = default;

// Linux XP2 RVA 0x227b140
// Linux XP2 RVA 0x227b170
District_BuildChargeProduction::~District_BuildChargeProduction() = default;

} // namespace GameCore::Definition
