#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f55b0
GameCore::Definition::District_BuildChargeProduction * District_BuildChargeProductionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230390
    auto* row = new District_BuildChargeProduction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetPercentProductionPerCharge(query->GetInt(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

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

// Linux XP2 RVA 0x21f5670
const char * District_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_BuildChargeProductions";
}

// Linux XP2 RVA 0x21f5680
const char * District_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, PercentProductionPerCharge, UnitType FROM "
           "District_BuildChargeProductions ORDER BY rowid";
}

} // namespace GameCore::Definition
