#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GameSpeed_Duration.cpp.h"
#include "au/GameCore/Definition/GameSpeed_DurationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9d40
GameCore::Definition::GameSpeed_Duration * GameSpeed_DurationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22353e0
    auto* row = new GameSpeed_Duration();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameSpeedScalingType(query->GetText(1));
    row->SetNumberOfTurnsOnStandard(query->GetInt(2));
    row->SetNumberOfTurnsScaled(query->GetInt(3));
    return row;
}

} // namespace GameCore::Definition
