#pragma once
#include "GameCore/Definition/AiListCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * AiListCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiLists";
}
}
namespace GameCore::Definition {
inline const char * AiListCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, ListType, MaxDifficulty, MinDifficulty, System FROM AiLists "
           "ORDER BY rowid";
}
}
