#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8060
GameCore::Definition::Agenda * AgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Agenda>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetOperationList(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x21e8180
const char * AgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Agendas";
}

// Linux XP2 RVA 0x21e8190
const char * AgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, Description, Name, OperationList FROM Agendas ORDER BY rowid";
}

} // namespace GameCore::Definition
