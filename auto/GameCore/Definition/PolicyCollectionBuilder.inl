#pragma once
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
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
