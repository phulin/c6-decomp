#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe040
GameCore::Definition::GreatWork_MODE * GreatWork_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GreatWork_MODE>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetRequiredGovernor(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21fe100
const char * GreatWork_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_MODE";
}

// Linux XP2 RVA 0x21fe110
const char * GreatWork_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, RequiredGovernor FROM GreatWorks_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
