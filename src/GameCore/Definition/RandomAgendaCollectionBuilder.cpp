#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207dc0
RandomAgenda* RandomAgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomAgenda>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetGameLimit(query->GetInt(2));
    return row.release();
}

// Linux XP2 RVA 0x2207e70
const char* RandomAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendas";
}

// Linux XP2 RVA 0x2207e80
const char* RandomAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, GameLimit FROM RandomAgendas ORDER BY rowid";
}

} // namespace GameCore::Definition
