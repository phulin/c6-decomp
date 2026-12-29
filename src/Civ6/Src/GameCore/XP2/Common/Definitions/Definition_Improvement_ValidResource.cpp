#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
