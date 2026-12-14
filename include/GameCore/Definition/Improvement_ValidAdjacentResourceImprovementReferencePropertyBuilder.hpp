#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
