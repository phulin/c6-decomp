#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
namespace GameCore::Definition {
inline const char * RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaCivicTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Civics as T3 on T3.CivicType = T2.CivicType "
           "inner join RandomAgendasForCivic as T4 on T4.CivicType = T3.CivicType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(RandomAgendaForCivic * randomAgendaForCivic, AgendaTagReferenceCollection && agendaTagCollection) {
    randomAgendaForCivic->SetAgendaTagCollection(std::move(agendaTagCollection));
}
}
