#pragma once
#include "GameCore/Definition/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
namespace GameCore::Definition {
inline const char * CivilizationCityNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CityNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationCityNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CityNameReferenceCollection && cityNameCollection) {
    civilization->SetCityNameCollection(std::move(cityNameCollection));
}
}
