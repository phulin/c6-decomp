#pragma once
#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * AgendaTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTags";
}
}
namespace GameCore::Definition {
inline const char * AgendaTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTagType FROM AgendaTags ORDER BY rowid";
}
}
