#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBuildingReferencePropertyBuilder : public ScalerPropertyBuilder<BoostBuildingReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition
