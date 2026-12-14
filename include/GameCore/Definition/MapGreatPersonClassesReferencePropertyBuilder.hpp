#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class MapGreatPersonClassesReferencePropertyBuilder : public CollectionPropertyBuilder<MapGreatPersonClassesReferencePropertyBuilder, Map_GreatPersonClassReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
};

} // namespace GameCore::Definition
