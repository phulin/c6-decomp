#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
namespace GameCore::Definition {
inline const char * RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join Agendas as T2 on T2.AgendaType = T1.AgendaType "
           "inner join RandomAgendas_XP2 as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::AssignProperty(RandomAgenda_XP2 * randomAgenda_XP2, RandomAgendaReferenceCollection && randomAgendaCollection) {
    randomAgenda_XP2->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}
}
