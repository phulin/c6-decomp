#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorModifiers.h"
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
