#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_agenda_in_era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208290
RandomAgendaInEra* RandomAgendaInEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomAgendaInEra>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2208360
const char* RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasInEra";
}

// Linux XP2 RVA 0x2208370
const char* RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, NumAgendas, VisibilityType FROM RandomAgendasInEra ORDER BY rowid";
}

} // namespace GameCore::Definition
