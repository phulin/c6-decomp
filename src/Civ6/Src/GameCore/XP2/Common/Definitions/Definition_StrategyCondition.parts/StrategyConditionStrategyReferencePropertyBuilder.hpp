#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Strategy; }
namespace GameCore::Definition { class StrategyCondition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class StrategyConditionStrategyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e50
    static void AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference);
};

} // namespace GameCore::Definition
