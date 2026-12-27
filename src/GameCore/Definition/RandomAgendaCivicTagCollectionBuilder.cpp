#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "au/GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ef0
GameCore::Definition::RandomAgendaCivicTag * RandomAgendaCivicTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22445e0
    auto* row = new RandomAgendaCivicTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetCivicType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
