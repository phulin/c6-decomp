#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edaa0
GameCore::Definition::Building_BuildChargeProduction * Building_BuildChargeProductionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226eb0
    auto* row = new Building_BuildChargeProduction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetPercentProductionPerCharge(query->GetInt(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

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

// Linux XP2 RVA 0x21edb60
const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_BuildChargeProductions";
}

// Linux XP2 RVA 0x21edb70
const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, PercentProductionPerCharge, UnitType FROM "
           "Building_BuildChargeProductions ORDER BY rowid";
}

} // namespace GameCore::Definition
