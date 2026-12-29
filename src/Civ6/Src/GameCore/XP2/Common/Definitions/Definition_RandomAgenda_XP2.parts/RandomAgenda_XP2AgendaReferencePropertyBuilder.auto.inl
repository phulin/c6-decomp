#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
namespace GameCore::Definition {
inline const char * RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaReference(value);
}
}
