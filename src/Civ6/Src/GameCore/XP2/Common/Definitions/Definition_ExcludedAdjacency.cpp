#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ExcludedAdjacencyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8330
GameCore::Definition::ExcludedAdjacency * ExcludedAdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232fb0
    auto* row = new ExcludedAdjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTraitType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
