#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CityName; }
namespace GameCore::Definition { class Civilization; }

#include "GameCore/Definition/CityNameReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationCityNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName> > {
public:
    // XP2 declaration 0x2289a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2289b10
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection);
};

} // namespace GameCore::Definition
