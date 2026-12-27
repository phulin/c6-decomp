#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "au/GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200070
GameCore::Definition::Improvement_InvalidAdjacentFeature * Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223bde0
    auto* row = new Improvement_InvalidAdjacentFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
