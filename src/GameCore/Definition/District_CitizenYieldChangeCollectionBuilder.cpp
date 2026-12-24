#include "GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5830
GameCore::Definition::District_CitizenYieldChange * District_CitizenYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230690
    auto* row = new District_CitizenYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f58f0
const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_CitizenYieldChanges";
}

// Linux XP2 RVA 0x21f5900
const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChange, YieldType FROM District_CitizenYieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
