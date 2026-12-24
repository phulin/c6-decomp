#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208290
GameCore::Definition::RandomAgendaInEra * RandomAgendaInEraCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244a80
    auto* row = new RandomAgendaInEra();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2208360
const char * RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasInEra";
}

// Linux XP2 RVA 0x2208370
const char * RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, NumAgendas, VisibilityType FROM RandomAgendasInEra ORDER BY rowid";
}

} // namespace GameCore::Definition
