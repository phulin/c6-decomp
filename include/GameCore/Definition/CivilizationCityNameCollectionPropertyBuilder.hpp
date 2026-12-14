#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationCityNameCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationCityNameCollectionPropertyBuilder, CityNameReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
};

} // namespace GameCore::Definition
