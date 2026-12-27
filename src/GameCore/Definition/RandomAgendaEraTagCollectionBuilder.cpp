#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "au/GameCore/Definition/RandomAgendaEraTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * RandomAgendaEraTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244650
    auto* row = new RandomAgendaEraTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetEraType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
