#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee800
GameCore::Definition::Building_YieldChangeBonusWithPower * Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227e20
    auto* row = new Building_YieldChangeBonusWithPower();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ee8c0
const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChangesBonusWithPower";
}

// Linux XP2 RVA 0x21ee8d0
const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChangesBonusWithPower ORDER BY"
           " rowid";
}

} // namespace GameCore::Definition
