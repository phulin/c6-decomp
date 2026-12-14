#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299010
    static const char * GetPropertySql();
    // XP2 declaration 0x2299020
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
