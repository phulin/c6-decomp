#pragma once
#include "GameCore/Definition/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
namespace GameCore::Definition {
inline const char * NamedDesertDesertCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedDesertCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedDeserts as T3 on T3.NamedDesertType = T2.NamedDesertType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedDesertDesertCivilizationsPropertyBuilder::AssignProperty(NamedDesert * namedDesert, CivilizationReferenceCollection && desertCivilizations) {
    namedDesert->SetDesertCivilizations(std::move(desertCivilizations));
}
}
