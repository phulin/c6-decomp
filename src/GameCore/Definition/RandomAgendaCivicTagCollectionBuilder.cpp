#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ef0
GameCore::Definition::RandomAgendaCivicTag * RandomAgendaCivicTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22445e0
    auto* row = new RandomAgendaCivicTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetCivicType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2207f90
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaCivicTags";
}

// Linux XP2 RVA 0x2207fa0
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, CivicType FROM RandomAgendaCivicTags ORDER BY rowid";
}

} // namespace GameCore::Definition
