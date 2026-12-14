#include "GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/random_agenda_in_era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c670
const char* RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaEraTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Eras as T3 on T3.EraType = T2.EraType "
           "inner join RandomAgendasInEra as T4 on T4.EraType = T3.EraType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229c6b0
void RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(
    RandomAgendaInEra* row, AgendaTagReferenceCollection&& value) {
    row->SetAgendaTagCollection(std::move(value));
}

} // namespace GameCore::Definition
