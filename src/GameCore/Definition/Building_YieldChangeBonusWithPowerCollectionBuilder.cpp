#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/building_yield_change_bonus_with_power.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee800
Building_YieldChangeBonusWithPower* Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Building_YieldChangeBonusWithPower>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21ee8c0
const char* Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChangesBonusWithPower";
}

// Linux XP2 RVA 0x21ee8d0
const char* Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChangesBonusWithPower ORDER BY"
           " rowid";
}

} // namespace GameCore::Definition
