#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GameSpeed_ScalingCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ec0
GameCore::Definition::GameSpeed_Scaling * GameSpeed_ScalingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235450
    auto* row = new GameSpeed_Scaling();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultCostMultiplier(query->GetInt(1));
    row->SetGameSpeedScalingType(query->GetText(2));
    row->SetGameSpeedType(query->GetText(3));
    row->SetScalingType(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition
