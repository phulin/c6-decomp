#include <utility>
#include "GameCore/Definition/CivilizationCityNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CityName.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289a80
const char * CivilizationCityNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CityNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2289b10
void CivilizationCityNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CityNameReferenceCollection && cityNameCollection) {
    civilization->SetCityNameCollection(std::move(cityNameCollection));
}

} // namespace GameCore::Definition
