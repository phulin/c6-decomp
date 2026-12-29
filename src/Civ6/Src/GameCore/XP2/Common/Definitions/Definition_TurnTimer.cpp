#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TurnTimer.cpp.h"
#include "au/GameCore/Definition/TurnTimerCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ad20
GameCore::Definition::TurnTimer * TurnTimerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273220
    auto* row = new TurnTimer();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetName(query->GetText(2));
    row->SetTurnTimerType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
