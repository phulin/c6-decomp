#pragma once
#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
namespace GameCore::Definition {
inline const char * NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedOceans as T3 on T3.NamedOceanType = T2.NamedOceanType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(NamedOcean * namedOcean, CivilizationReferenceCollection && oceanCivilizations) {
    namedOcean->SetOceanCivilizations(std::move(oceanCivilizations));
}
}
