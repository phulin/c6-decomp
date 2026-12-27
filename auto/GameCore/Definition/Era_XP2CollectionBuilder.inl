#pragma once
#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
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
