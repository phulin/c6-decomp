#include <utility>
#include "GameCore/Definition/AgendaTagRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282dd0
const char * AgendaTagRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "inner join AgendaTags as T3 on T3.AgendaTagType = T2.AgendaTag "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2282e10
void AgendaTagRandomAgendaCollectionPropertyBuilder::AssignProperty(AgendaTag * agendaTag, AgendaReferenceCollection && randomAgendaCollection) {
    agendaTag->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}

} // namespace GameCore::Definition
