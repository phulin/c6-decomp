#include "GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5380
GameCore::Definition::DistrictReplace * DistrictReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ffb0
    auto* row = new DistrictReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueDistrictType(query->GetText(1));
    row->SetReplacesDistrictType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f5420
const char * DistrictReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DistrictReplaces";
}

// Linux XP2 RVA 0x21f5430
const char * DistrictReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueDistrictType, ReplacesDistrictType FROM DistrictReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
