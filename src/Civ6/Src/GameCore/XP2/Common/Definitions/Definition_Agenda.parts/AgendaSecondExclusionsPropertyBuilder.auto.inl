#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
namespace GameCore::Definition {
inline const char * AgendaSecondExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaTwo "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AgendaSecondExclusionsPropertyBuilder::AssignProperty(Agenda * agenda, AgendaReferenceCollection && secondExclusions) {
    agenda->SetSecondExclusions(std::move(secondExclusions));
}
}
