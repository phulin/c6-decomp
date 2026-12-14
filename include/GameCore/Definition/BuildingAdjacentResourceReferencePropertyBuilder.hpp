#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingAdjacentResourceReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingAdjacentResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference);
};

} // namespace GameCore::Definition
