#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Strategy_YieldPriorityYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Strategy_YieldPriorityYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
