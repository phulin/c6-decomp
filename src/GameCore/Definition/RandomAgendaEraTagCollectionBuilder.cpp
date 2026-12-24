#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * RandomAgendaEraTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244650
    auto* row = new RandomAgendaEraTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetEraType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2208090
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaEraTags";
}

// Linux XP2 RVA 0x22080a0
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, EraType FROM RandomAgendaEraTags ORDER BY rowid";
}

} // namespace GameCore::Definition
