#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "au/GameCore/Definition/DiplomaticTriggerCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3c40
GameCore::Definition::DiplomaticTrigger * DiplomaticTriggerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d3f0
    auto* row = new DiplomaticTrigger();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTriggerType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
