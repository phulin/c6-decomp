#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ef0
RandomAgendaCivicTag* RandomAgendaCivicTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomAgendaCivicTag>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetCivicType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2207f90
const char* RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaCivicTags";
}

// Linux XP2 RVA 0x2207fa0
const char* RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, CivicType FROM RandomAgendaCivicTags ORDER BY rowid";
}

} // namespace GameCore::Definition
