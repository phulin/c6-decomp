#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedVolcanoes as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.NamedVolcanoType = T1.NamedVolcanoType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization * row, const GameCore::Definition::NamedVolcano * value) {
    row->SetNamedVolcanoReference(value);
}
}
