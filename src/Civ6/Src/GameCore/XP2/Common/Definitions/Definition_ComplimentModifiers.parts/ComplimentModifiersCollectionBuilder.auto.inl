#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ComplimentModifiers";
}
}
namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM ComplimentModifiers ORDER BY rowid";
}
}
