#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangePseudoYieldReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb40
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb50
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
