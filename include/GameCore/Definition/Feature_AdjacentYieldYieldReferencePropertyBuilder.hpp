#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_AdjacentYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2293930
    static const char * GetPropertySql();
    // XP2 declaration 0x2293960
    static void AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
