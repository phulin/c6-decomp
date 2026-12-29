#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
namespace GameCore::Definition {
inline const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkObjectTypes";
}
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkObjectType, IconString, Name, PseudoYieldType, Value FROM "
           "GreatWorkObjectTypes ORDER BY rowid";
}
}
