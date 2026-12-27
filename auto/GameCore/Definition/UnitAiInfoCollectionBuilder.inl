#pragma once
#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitAiInfoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiInfos";
}
}
namespace GameCore::Definition {
inline const char * UnitAiInfoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, UnitType FROM UnitAiInfos ORDER BY rowid";
}
}
