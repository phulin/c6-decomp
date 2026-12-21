#include "GameCore/Definition/AgendaTraitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AgendaTrait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8450
GameCore::Definition::AgendaTrait * AgendaTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221130
    auto* row = new AgendaTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21e84f0
const char * AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTraits";
}

// Linux XP2 RVA 0x21e8500
const char * AgendaTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, TraitType FROM AgendaTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
