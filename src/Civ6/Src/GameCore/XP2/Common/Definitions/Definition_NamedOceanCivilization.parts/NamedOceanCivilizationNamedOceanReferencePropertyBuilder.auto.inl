#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.parts/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
namespace GameCore::Definition {
inline const char * NamedOceanCivilizationNamedOceanReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedOceans as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.NamedOceanType = T1.NamedOceanType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedOceanCivilizationNamedOceanReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedOceanCivilization * row, const GameCore::Definition::NamedOcean * value) {
    row->SetNamedOceanReference(value);
}
}
