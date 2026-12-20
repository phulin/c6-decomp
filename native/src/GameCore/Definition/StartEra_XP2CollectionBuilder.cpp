#include "GameCore/Definition/StartEra_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartEra_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218460
GameCore::Definition::StartEra_XP2 * StartEra_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<StartEra_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiploVP(query->GetInt(1));
    row->SetEraType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2218520
const char * StartEra_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras_XP2";
}

// Linux XP2 RVA 0x2218530
const char * StartEra_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiploVP, EraType FROM StartEras_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
