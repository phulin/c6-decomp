#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CongressAiChangePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bb40
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb50
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace xp2::GameCore::Definition
