#pragma once
#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedSea.hpp"
namespace GameCore::Definition {
inline const char * NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedSeaCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedSeas as T3 on T3.NamedSeaType = T2.NamedSeaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(NamedSea * namedSea, CivilizationReferenceCollection && seaCivilizations) {
    namedSea->SetSeaCivilizations(std::move(seaCivilizations));
}
}
