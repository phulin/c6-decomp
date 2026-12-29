#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
namespace GameCore::Definition {
inline const char * AgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Agendas";
}
}
namespace GameCore::Definition {
inline const char * AgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, Description, Name, OperationList FROM Agendas ORDER BY rowid";
}
}
