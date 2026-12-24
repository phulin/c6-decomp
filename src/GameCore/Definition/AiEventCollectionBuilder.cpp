#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiEvent.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e87b0
GameCore::Definition::AiEvent * AiEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221480
    auto* row = new AiEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21e8830
const char * AiEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiEvents";
}

// Linux XP2 RVA 0x21e8840
const char * AiEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM AiEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
