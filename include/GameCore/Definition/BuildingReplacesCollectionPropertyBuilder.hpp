#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingReplacesCollectionPropertyBuilder : public CollectionPropertyBuilder<BuildingReplacesCollectionPropertyBuilder, BuildingReplaceReferenceCollection> {
public:
    // XP2 declaration 0x2285c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c30
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
