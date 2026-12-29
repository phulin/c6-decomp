#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
namespace GameCore::Definition {
inline const char * AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join Agendas as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(Agenda * agenda, RandomAgendaReferenceCollection && randomAgendaCollection) {
    agenda->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}
}
