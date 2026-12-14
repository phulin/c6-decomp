#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingTraitReferencePropertyBuilder : public ScalerPropertyBuilder<BuildingTraitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
