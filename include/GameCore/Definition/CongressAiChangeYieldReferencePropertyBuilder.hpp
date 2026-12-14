#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bba0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bbb0
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
