#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
namespace GameCore::Definition {
inline const char * NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedVolcanoes as T3 on T3.NamedVolcanoType = T2.NamedVolcanoType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(NamedVolcano * namedVolcano, CivilizationReferenceCollection && volcanoCivilizations) {
    namedVolcano->SetVolcanoCivilizations(std::move(volcanoCivilizations));
}
}
