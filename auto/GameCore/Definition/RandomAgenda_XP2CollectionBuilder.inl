#pragma once
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomAgenda_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendas_XP2";
}
}
namespace GameCore::Definition {
inline const char * RandomAgenda_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, AgendaType, RequiresReligion FROM RandomAgendas_XP2 ORDER BY rowid";
}
}
