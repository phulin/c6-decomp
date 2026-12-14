#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingYieldsPerEraPropertyBuilder : public CollectionPropertyBuilder<BuildingYieldsPerEraPropertyBuilder, Building_YieldPerEraReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};

} // namespace GameCore::Definition
