#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
namespace GameCore::Definition {
inline const char * AiEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiEvents";
}
}
namespace GameCore::Definition {
inline const char * AiEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM AiEvents ORDER BY rowid";
}
}
