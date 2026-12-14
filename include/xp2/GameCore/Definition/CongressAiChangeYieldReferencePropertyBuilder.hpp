#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CongressAiChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bba0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bbb0
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
