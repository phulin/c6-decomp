#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AgendaTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8360
GameCore::Definition::AgendaTag * AgendaTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AgendaTag>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTagType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x21e83e0
const char * AgendaTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTags";
}

// Linux XP2 RVA 0x21e83f0
const char * AgendaTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTagType FROM AgendaTags ORDER BY rowid";
}

} // namespace GameCore::Definition
