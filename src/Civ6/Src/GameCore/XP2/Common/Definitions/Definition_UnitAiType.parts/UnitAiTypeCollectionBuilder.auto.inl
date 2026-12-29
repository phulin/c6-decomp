#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
namespace GameCore::Definition {
inline const char * UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiTypes";
}
}
namespace GameCore::Definition {
inline const char * UnitAiTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, Priority, TypeValue FROM UnitAiTypes ORDER BY rowid";
}
}
