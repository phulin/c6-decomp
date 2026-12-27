#include "GameCore/Definition/AgendaFirstExclusionsPropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282270
const char * AgendaFirstExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaTwo = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaOne "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22822d0
void AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    agenda->SetFirstExclusions(std::move(firstExclusions));
}

} // namespace GameCore::Definition
