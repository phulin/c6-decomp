#include <utility>
#include "GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c210
const char * RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaCivicTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Civics as T3 on T3.CivicType = T2.CivicType "
           "inner join RandomAgendasForCivic as T4 on T4.CivicType = T3.CivicType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229c2d0
void RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(RandomAgendaForCivic * randomAgendaForCivic, AgendaTagReferenceCollection && agendaTagCollection) {
    randomAgendaForCivic->SetAgendaTagCollection(std::move(agendaTagCollection));
}

} // namespace GameCore::Definition
