#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "au/GameCore/Definition/RandomAgenda_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208410
GameCore::Definition::RandomAgenda_XP2 * RandomAgenda_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244e40
    auto* row = new RandomAgenda_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetAgendaType(query->GetText(2));
    row->SetIsRequiresReligion(query->GetBool(3));
    return row;
}





} // namespace GameCore::Definition
