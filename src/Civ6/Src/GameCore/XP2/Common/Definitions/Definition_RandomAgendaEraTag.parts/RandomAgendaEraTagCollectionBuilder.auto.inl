#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaEraTag.h"
namespace GameCore::Definition {
inline const char * RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaEraTags";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, EraType FROM RandomAgendaEraTags ORDER BY rowid";
}
}
