#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ded0
GameCore::Definition::UnitReplace * UnitReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitReplace>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueUnitType(query->GetText(1));
    row->SetReplacesUnitType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x221df70
const char * UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitReplaces";
}

// Linux XP2 RVA 0x221df80
const char * UnitReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueUnitType, ReplacesUnitType FROM UnitReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
