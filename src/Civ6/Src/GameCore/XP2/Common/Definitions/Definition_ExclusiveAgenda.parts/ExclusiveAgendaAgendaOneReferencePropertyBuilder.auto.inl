#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.parts/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
namespace GameCore::Definition {
inline const char * ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaOneReference(value);
}
}
