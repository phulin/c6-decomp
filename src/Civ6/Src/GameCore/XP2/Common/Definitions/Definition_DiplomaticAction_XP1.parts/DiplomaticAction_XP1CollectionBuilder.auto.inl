#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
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
