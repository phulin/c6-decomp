#pragma once
#include "GameCore/Definition/AiEventCollectionBuilder.hpp"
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
