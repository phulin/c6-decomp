#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
