#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "au/GameCore/Definition/Improvement_ValidResourceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b80
GameCore::Definition::Improvement_ValidResource * Improvement_ValidResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ce80
    auto* row = new Improvement_ValidResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetIsMustRemoveFeature(query->GetBool(2));
    row->SetResourceType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
