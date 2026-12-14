#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<BoostImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
