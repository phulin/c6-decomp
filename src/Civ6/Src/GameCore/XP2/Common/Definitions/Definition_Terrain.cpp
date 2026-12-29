#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/TerrainCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219c40
GameCore::Definition::Terrain * TerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271ee0
    auto* row = new Terrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAntiquityPriority(query->GetInt(1));
    row->SetAppeal(query->GetInt(2));
    row->SetDefenseModifier(query->GetInt(3));
    row->SetIsHills(query->GetBool(4));
    row->SetIsImpassable(query->GetBool(5));
    row->SetInfluenceCost(query->GetInt(6));
    row->SetIsMountain(query->GetBool(7));
    row->SetMovementCost(query->GetInt(8));
    row->SetName(query->GetText(9));
    row->SetIsShallowWater(query->GetBool(10));
    row->SetSightModifier(query->GetInt(11));
    row->SetSightThroughModifier(query->GetInt(12));
    row->SetTerrainType(query->GetText(13));
    row->SetIsWater(query->GetBool(14));
    return row;
}

} // namespace GameCore::Definition
