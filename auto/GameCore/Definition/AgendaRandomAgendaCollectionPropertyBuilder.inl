#pragma once
#include "GameCore/Definition/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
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
