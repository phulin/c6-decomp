#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyRandomCostTechnologyReferencePropertyBuilder : public ScalerPropertyBuilder<TechnologyRandomCostTechnologyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TechnologyRandomCost * technologyRandomCost, const GameCore::Definition::Technology * technologyReference);
};

} // namespace GameCore::Definition
