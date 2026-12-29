#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GameSpeed_TurnCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9ff0
GameCore::Definition::GameSpeed_Turn * GameSpeed_TurnCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235630
    auto* row = new GameSpeed_Turn();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameSpeedType(query->GetText(1));
    row->SetMonthIncrement(query->GetInt(2));
    row->SetTurnsPerIncrement(query->GetInt(3));
    return row;
}

} // namespace GameCore::Definition
