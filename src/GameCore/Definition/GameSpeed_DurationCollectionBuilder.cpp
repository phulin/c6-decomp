#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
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
