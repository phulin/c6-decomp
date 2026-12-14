#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingYieldChangesPropertyBuilder : public CollectionPropertyBuilder<BuildingYieldChangesPropertyBuilder, Building_YieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x2286990
    static const char * GetPropertySql();
    // XP2 declaration 0x2286a20
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
