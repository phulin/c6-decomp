#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.parts/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
namespace GameCore::Definition {
inline const char * NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedLakeCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedLakes as T3 on T3.NamedLakeType = T2.NamedLakeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(NamedLake * namedLake, CivilizationReferenceCollection && lakeCivilizations) {
    namedLake->SetLakeCivilizations(std::move(lakeCivilizations));
}
}
