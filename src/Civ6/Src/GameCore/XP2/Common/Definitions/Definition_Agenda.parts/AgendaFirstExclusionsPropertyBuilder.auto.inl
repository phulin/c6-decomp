#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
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
