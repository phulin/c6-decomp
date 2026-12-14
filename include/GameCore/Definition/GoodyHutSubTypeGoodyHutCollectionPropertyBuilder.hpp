#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder : public CollectionPropertyBuilder<GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GoodyHutSubTypeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
};

} // namespace GameCore::Definition
