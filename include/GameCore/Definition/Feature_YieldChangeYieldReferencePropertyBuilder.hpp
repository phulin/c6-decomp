#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_YieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Feature_YieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature_YieldChange * feature_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
