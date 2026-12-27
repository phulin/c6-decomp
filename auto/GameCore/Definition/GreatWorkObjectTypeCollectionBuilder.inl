#pragma once
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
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
