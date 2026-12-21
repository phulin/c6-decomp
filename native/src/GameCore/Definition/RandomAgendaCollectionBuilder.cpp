#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207dc0
GameCore::Definition::RandomAgenda * RandomAgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244340
    auto* row = new RandomAgenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetGameLimit(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x2207e70
const char * RandomAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendas";
}

// Linux XP2 RVA 0x2207e80
const char * RandomAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, GameLimit FROM RandomAgendas ORDER BY rowid";
}

} // namespace GameCore::Definition
