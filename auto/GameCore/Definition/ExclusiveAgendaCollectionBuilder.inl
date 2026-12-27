#pragma once
#include "GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ExclusiveAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExclusiveAgendas";
}
}
namespace GameCore::Definition {
inline const char * ExclusiveAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaOne, AgendaTwo FROM ExclusiveAgendas ORDER BY rowid";
}
}
