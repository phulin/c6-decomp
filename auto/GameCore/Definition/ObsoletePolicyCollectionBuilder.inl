#pragma once
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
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
