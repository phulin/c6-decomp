#include <utility>
#include "GameCore/Definition/AgendaSecondExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282930
const char * AgendaSecondExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaTwo "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2282940
void AgendaSecondExclusionsPropertyBuilder::AssignProperty(Agenda * agenda, AgendaReferenceCollection && secondExclusions) {
    agenda->SetSecondExclusions(std::move(secondExclusions));
}

} // namespace GameCore::Definition
