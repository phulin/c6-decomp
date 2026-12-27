#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "au/GameCore/Definition/Resource_ValidFeatureCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216660
GameCore::Definition::Resource_ValidFeature * Resource_ValidFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cf20
    auto* row = new Resource_ValidFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
