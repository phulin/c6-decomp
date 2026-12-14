#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2293a00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293a30
    static void AssignProperty(GameCore::Definition::Feature_YieldChange * feature_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
