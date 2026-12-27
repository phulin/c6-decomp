#include "GameCore/Definition/StartingBoostedCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "au/GameCore/Definition/StartingBoostedCivicCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218580
GameCore::Definition::StartingBoostedCivic * StartingBoostedCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f0e0
    auto* row = new StartingBoostedCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
