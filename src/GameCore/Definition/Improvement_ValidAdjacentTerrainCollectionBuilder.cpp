#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "au/GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22006a0
GameCore::Definition::Improvement_ValidAdjacentTerrain * Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c6e0
    auto* row = new Improvement_ValidAdjacentTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
