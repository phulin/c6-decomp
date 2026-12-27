#pragma once
#include "GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions_XP2";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiplomaticActionType, FavorCost, GrievanceCost, GrievancesForRefusal, "
           "GrievancesPerIncursion, PromiseType, RequiredPromise FROM DiplomaticActions_XP2 ORDER BY rowid";
}
}
