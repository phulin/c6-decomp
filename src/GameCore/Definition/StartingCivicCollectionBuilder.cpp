#include "GameCore/Definition/StartingCivicCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "au/GameCore/Definition/StartingCivicCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189e0
GameCore::Definition::StartingCivic * StartingCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fa70
    auto* row = new StartingCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
