#pragma once
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendas";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, GameLimit FROM RandomAgendas ORDER BY rowid";
}
}
