#pragma once
#include "GameCore/Definition/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
namespace GameCore::Definition {
inline const char * AgendaTagRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "inner join AgendaTags as T3 on T3.AgendaTagType = T2.AgendaTag "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AgendaTagRandomAgendaCollectionPropertyBuilder::AssignProperty(AgendaTag * agendaTag, AgendaReferenceCollection && randomAgendaCollection) {
    agendaTag->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}
}
