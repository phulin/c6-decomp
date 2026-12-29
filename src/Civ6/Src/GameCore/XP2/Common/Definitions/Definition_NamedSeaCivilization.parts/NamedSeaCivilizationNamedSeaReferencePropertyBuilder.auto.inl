#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.parts/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
namespace GameCore::Definition {
inline const char * NamedSeaCivilizationNamedSeaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedSeas as T1 "
           "inner join NamedSeaCivilizations as T2 on T2.NamedSeaType = T1.NamedSeaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedSeaCivilizationNamedSeaReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedSeaCivilization * row, const GameCore::Definition::NamedSea * value) {
    row->SetNamedSeaReference(value);
}
}
