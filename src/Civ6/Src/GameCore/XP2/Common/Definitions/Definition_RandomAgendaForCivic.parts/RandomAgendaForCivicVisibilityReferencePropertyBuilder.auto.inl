#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
namespace GameCore::Definition {
inline const char * RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Visibilities as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.VisibilityType = T1.VisibilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * row, const GameCore::Definition::Visibility * value) {
    row->SetVisibilityReference(value);
}
}
