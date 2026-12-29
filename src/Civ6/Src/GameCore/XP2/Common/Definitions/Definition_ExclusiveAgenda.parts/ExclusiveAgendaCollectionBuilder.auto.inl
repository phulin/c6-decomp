#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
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
