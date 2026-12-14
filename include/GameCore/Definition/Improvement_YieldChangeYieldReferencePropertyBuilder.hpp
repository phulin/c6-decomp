#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_YieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_YieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
