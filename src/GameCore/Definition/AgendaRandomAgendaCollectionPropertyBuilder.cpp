#include "GameCore/Definition/AgendaRandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22825b0
const char* AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join Agendas as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2282640
void AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(
    Agenda* row, RandomAgendaReferenceCollection&& value) {
    row->SetRandomAgendaCollection(std::move(value));
}

} // namespace GameCore::Definition
