#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201850
GameCore::Definition::Leader_XP2 * Leader_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Leader_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    row->SetMinorCivBonusType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetIsOceanStart(query->GetBool(3));
    return row.release();
}

// Linux XP2 RVA 0x2201930
const char * Leader_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders_XP2";
}

// Linux XP2 RVA 0x2201940
const char * Leader_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, MinorCivBonusType, OceanStart FROM Leaders_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
