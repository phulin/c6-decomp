#pragma once
#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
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
