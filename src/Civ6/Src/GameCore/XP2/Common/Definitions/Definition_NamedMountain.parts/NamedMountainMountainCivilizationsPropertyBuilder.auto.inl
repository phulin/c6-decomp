#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.parts/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
namespace GameCore::Definition {
inline const char * NamedMountainMountainCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedMountains as T3 on T3.NamedMountainType = T2.NamedMountainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedMountainMountainCivilizationsPropertyBuilder::AssignProperty(NamedMountain * namedMountain, CivilizationReferenceCollection && mountainCivilizations) {
    namedMountain->SetMountainCivilizations(std::move(mountainCivilizations));
}
}
