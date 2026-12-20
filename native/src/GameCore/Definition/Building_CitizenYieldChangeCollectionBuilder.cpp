#include "GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edc00
GameCore::Definition::Building_CitizenYieldChange * Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Building_CitizenYieldChange>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21edcc0
const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_CitizenYieldChanges";
}

// Linux XP2 RVA 0x21edcd0
const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_CitizenYieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
