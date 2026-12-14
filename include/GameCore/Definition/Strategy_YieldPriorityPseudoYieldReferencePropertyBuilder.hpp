#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e80
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
