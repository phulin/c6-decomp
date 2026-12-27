#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "au/GameCore/Definition/StartBiasFeatureCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c60
GameCore::Definition::StartBiasFeature * StartBiasFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e510
    auto* row = new StartBiasFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetFeatureType(query->GetText(2));
    row->SetTier(query->GetInt(3));
    return row;
}





} // namespace GameCore::Definition
