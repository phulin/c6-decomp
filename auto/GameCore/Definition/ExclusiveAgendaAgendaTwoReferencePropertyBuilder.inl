#pragma once
#include "GameCore/Definition/ExclusiveAgendaAgendaTwoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
namespace GameCore::Definition {
inline const char * ExclusiveAgendaAgendaTwoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaTwo = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ExclusiveAgendaAgendaTwoReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaTwoReference(value);
}
}
