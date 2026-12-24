#include "GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationLeader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efe30
GameCore::Definition::CivilizationLeader * CivilizationLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a4b0
    auto* row = new CivilizationLeader();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCapitalName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetLeaderType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21efef0
const char * CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLeaders";
}

// Linux XP2 RVA 0x21eff00
const char * CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CapitalName, CivilizationType, LeaderType FROM CivilizationLeaders ORDER BY rowid";
}

} // namespace GameCore::Definition
