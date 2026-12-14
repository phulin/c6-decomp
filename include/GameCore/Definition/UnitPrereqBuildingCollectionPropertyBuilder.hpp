#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPrereqBuildingCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitPrereqBuildingCollectionPropertyBuilder, BuildingReferenceCollection> {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};

} // namespace GameCore::Definition
