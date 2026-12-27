#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "au/GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200580
GameCore::Definition::Improvement_ValidAdjacentResource * Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c470
    auto* row = new Improvement_ValidAdjacentResource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
