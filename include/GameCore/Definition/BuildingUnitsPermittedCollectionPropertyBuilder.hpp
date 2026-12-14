#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingUnitsPermittedCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingUnitsPermittedCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    // XP2 declaration 0x2286320
    static const char * GetPropertySql();
    // XP2 declaration 0x2286360
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection);
};

} // namespace GameCore::Definition
