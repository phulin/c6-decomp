#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingYieldDistrictCopyReferencePropertyBuilder : public CollectionPropertyBuilder<BuildingYieldDistrictCopyReferencePropertyBuilder, Building_YieldDistrictCopyReferenceCollection> {
public:
    // XP2 declaration 0x2286d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2286da0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};

} // namespace GameCore::Definition
