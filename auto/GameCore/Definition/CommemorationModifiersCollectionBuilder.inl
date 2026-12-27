#pragma once
#include "GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationModifiers";
}
}
namespace GameCore::Definition {
inline const char * CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM CommemorationModifiers ORDER BY rowid";
}
}
