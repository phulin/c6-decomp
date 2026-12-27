#pragma once
#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorModifiers";
}
}
namespace GameCore::Definition {
inline const char * GovernorModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorType, ModifierId FROM GovernorModifiers ORDER BY rowid";
}
}
