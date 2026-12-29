#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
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
