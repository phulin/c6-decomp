#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StrategyConditionStrategyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e50
    static void AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference);
};

} // namespace xp2::GameCore::Definition
