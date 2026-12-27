#pragma once
#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
namespace GameCore::Definition {
inline const char * AgendaFirstExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaTwo = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaOne "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    agenda->SetFirstExclusions(std::move(firstExclusions));
}
}
