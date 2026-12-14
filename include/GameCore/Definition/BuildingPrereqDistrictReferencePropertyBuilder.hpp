#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingPrereqDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
