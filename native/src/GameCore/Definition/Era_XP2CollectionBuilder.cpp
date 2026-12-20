#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f82d0
const char * Era_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP2";
}

// Linux XP2 RVA 0x21f82e0
const char * Era_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraScoreThresholdShift, EraType, GrievanceDecayRate, TensionDecayRate, "
           "TradeRouteMinimumEndTurnChange FROM Eras_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
