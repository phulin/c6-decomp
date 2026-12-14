#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Strategy_YieldPriorityYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321eb0
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
