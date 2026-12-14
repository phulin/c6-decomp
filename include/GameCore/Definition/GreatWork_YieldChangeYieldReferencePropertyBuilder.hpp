#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<GreatWork_YieldChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
