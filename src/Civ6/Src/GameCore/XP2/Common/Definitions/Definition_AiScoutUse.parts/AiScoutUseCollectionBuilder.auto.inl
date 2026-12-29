#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
namespace GameCore::Definition {
inline const char * AiScoutUseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiScoutUses";
}
}
namespace GameCore::Definition {
inline const char * AiScoutUseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ScoutUseType FROM AiScoutUses ORDER BY rowid";
}
}
