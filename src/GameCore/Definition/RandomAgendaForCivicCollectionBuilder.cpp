#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "au/GameCore/Definition/RandomAgendaForCivicCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
