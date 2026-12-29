#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
namespace GameCore::Definition {
inline const char * PolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policies";
}
}
namespace GameCore::Definition {
inline const char * PolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ExplicitUnlock, GovernmentSlotType, Name, PolicyType, PrereqCivic, "
           "PrereqTech, RequiresGovernmentUnlock FROM Policies ORDER BY rowid";
}
}
