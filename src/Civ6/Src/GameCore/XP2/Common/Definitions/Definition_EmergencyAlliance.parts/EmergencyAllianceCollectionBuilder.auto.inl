#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
namespace GameCore::Definition {
inline const char * EmergencyAllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyAlliances";
}
}
namespace GameCore::Definition {
inline const char * EmergencyAllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duration, EmergencyText, EmergencyType, GoalText, GoalTrigger, InformTarget, "
           "KillFriendship, LockoutTime, MemberRequirementSet, Name, OpenBorders, RemovesWarState, ShareVis, "
           "TargetRequirementSet, Trigger, WarOnTarget FROM EmergencyAlliances ORDER BY rowid";
}
}
