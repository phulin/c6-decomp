#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingYieldsPerEraPropertyBuilder : public CollectionPropertyBuilder<BuildingYieldsPerEraPropertyBuilder, Building_YieldPerEraReferenceCollection> {
public:
    // XP2 declaration 0x2287090
    static const char * GetPropertySql();
    // XP2 declaration 0x2287120
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};

} // namespace GameCore::Definition
