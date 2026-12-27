#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Map; }
namespace GameCore::Definition { class Map_GreatPersonClass; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Map_GreatPersonClassReferenceCollection.hpp"

namespace GameCore::Definition {

class MapGreatPersonClassesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> > {
public:
    // XP2 declaration 0x2299880
    static const char * GetPropertySql();
    // XP2 declaration 0x2299940
    static void AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
};

} // namespace GameCore::Definition
