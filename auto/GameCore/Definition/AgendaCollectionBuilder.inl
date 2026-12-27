#pragma once
#include "GameCore/Definition/AgendaCollectionBuilder.hpp"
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
