#pragma once
#include "GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticActions_XP1";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, DiplomaticActionType, RequiresAllianceSoonToEnd, RequiresBrokenPromise, "
           "RequiresDifferentLateGovernment, RequiresGoldenAgeCommemorationType FROM DiplomaticActions_XP1 ORDER"
           " BY rowid";
}
}
