#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Terrain_YieldChangeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a060
GameCore::Definition::Terrain_YieldChange * Terrain_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22727e0
    auto* row = new Terrain_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTerrainType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
