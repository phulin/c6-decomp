#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_PillagedBuilding.cpp.h"
#include "au/GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245fd0
    auto* row = new RandomEvent_PillagedBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
