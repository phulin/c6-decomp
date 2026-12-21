#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DiplomaticStateCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3480
GameCore::Definition::DiplomaticState * DiplomaticStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c9e0
    auto* row = new DiplomaticState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticYieldBonus(query->GetInt(1));
    row->SetName(query->GetText(2));
    row->SetRelationshipLevel(query->GetInt(3));
    row->SetStateType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f3570
const char * DiplomaticStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStates";
}

// Linux XP2 RVA 0x21f3580
const char * DiplomaticStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticYieldBonus, Name, RelationshipLevel, StateType FROM DiplomaticStates ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
