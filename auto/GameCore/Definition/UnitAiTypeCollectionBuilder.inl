#pragma once
#include "GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"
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
