#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
namespace GameCore::Definition {
inline const char * RandomAgendaForCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}
}
