#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
namespace GameCore::Definition {
inline const char * Era_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP2";
}
}
namespace GameCore::Definition {
inline const char * Era_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraScoreThresholdShift, EraType, GrievanceDecayRate, TensionDecayRate, "
           "TradeRouteMinimumEndTurnChange FROM Eras_XP2 ORDER BY rowid";
}
}
