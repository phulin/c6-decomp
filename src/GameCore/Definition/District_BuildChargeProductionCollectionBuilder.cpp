#include "GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_BuildChargeProduction.hpp"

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
