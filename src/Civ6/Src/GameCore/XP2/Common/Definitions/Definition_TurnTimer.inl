#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
namespace GameCore::Definition {
inline const char * TurnTimerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnTimers";
}
}
namespace GameCore::Definition {
inline const char * TurnTimerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, TurnTimerType FROM TurnTimers ORDER BY rowid";
}
}
