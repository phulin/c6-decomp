#pragma once
#include "GameCore/Definition/TurnTimerCollectionBuilder.hpp"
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
