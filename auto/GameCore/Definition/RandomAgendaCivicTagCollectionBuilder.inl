#pragma once
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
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
