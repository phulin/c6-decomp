#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaCivicTag.h"
namespace GameCore::Definition {
inline const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaCivicTags";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, CivicType FROM RandomAgendaCivicTags ORDER BY rowid";
}
}
