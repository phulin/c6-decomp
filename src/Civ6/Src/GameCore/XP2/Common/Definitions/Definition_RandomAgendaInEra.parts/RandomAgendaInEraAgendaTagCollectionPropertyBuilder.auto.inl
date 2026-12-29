#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
namespace GameCore::Definition {
inline const char * RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaEraTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Eras as T3 on T3.EraType = T2.EraType "
           "inner join RandomAgendasInEra as T4 on T4.EraType = T3.EraType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(RandomAgendaInEra * randomAgendaInEra, AgendaTagReferenceCollection && agendaTagCollection) {
    randomAgendaInEra->SetAgendaTagCollection(std::move(agendaTagCollection));
}
}
