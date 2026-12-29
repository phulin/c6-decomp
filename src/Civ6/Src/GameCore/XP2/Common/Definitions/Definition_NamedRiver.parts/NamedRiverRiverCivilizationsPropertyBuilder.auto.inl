#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
namespace GameCore::Definition {
inline const char * NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedRivers as T3 on T3.NamedRiverType = T2.NamedRiverType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(NamedRiver * namedRiver, CivilizationReferenceCollection && riverCivilizations) {
    namedRiver->SetRiverCivilizations(std::move(riverCivilizations));
}
}
