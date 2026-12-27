#include "GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_BuildChargeProduction.hpp"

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
