#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208110
GameCore::Definition::RandomAgendaForCivic * RandomAgendaForCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22446c0
    auto* row = new RandomAgendaForCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x22081e0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasForCivic";
}

// Linux XP2 RVA 0x22081f0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, NumAgendas, VisibilityType FROM RandomAgendasForCivic ORDER BY rowid";
}

} // namespace GameCore::Definition
