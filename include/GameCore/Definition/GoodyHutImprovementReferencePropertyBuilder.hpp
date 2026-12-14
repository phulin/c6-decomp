#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GoodyHutImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<GoodyHutImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
