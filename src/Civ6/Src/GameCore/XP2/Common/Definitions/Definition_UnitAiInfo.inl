#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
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
