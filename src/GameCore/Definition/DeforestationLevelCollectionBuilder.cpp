#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "au/GameCore/Definition/DeforestationLevelCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2160
GameCore::Definition::DeforestationLevel * DeforestationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b730
    auto* row = new DeforestationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDeforestationPointsPerTurn(query->GetInt(1));
    row->SetDeforestationType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetMaxDeforestationPercent(query->GetInt(4));
    row->SetName(query->GetText(5));
    return row;
}





} // namespace GameCore::Definition
