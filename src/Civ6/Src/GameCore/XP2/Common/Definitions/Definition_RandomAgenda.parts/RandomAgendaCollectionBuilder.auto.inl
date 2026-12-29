#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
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
