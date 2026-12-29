#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.parts/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
namespace GameCore::Definition {
inline const char * NamedDesertCivilizationNamedDesertReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedDeserts as T1 "
           "inner join NamedDesertCivilizations as T2 on T2.NamedDesertType = T1.NamedDesertType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedDesertCivilizationNamedDesertReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedDesertCivilization * row, const GameCore::Definition::NamedDesert * value) {
    row->SetNamedDesertReference(value);
}
}
