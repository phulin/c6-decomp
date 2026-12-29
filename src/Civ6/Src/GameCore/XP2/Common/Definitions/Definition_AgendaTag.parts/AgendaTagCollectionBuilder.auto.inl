#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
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
