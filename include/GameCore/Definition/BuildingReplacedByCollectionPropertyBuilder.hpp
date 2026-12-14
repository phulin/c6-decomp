#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplacedByCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingReplacedByCollectionPropertyBuilder, BuildingReplaceReferenceCollection> {
public:
    // XP2 declaration 0x22858a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285930
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition
