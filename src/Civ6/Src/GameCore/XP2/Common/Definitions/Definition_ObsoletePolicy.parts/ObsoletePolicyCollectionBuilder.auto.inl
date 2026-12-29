#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
namespace GameCore::Definition {
inline const char * ObsoletePolicyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ObsoletePolicies";
}
}
namespace GameCore::Definition {
inline const char * ObsoletePolicyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ObsoletePolicy, PolicyType, RequiresAvailableGreatPersonClass FROM ObsoletePolicies "
           "ORDER BY rowid";
}
}
