#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
namespace GameCore::Definition {
inline const char * NamedRiverCivilizationNamedRiverReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedRivers as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.NamedRiverType = T1.NamedRiverType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedRiverCivilizationNamedRiverReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedRiverCivilization * row, const GameCore::Definition::NamedRiver * value) {
    row->SetNamedRiverReference(value);
}
}
