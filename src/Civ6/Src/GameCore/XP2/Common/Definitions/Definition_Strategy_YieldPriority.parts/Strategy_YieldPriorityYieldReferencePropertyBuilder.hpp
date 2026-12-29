#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Strategy_YieldPriority; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Strategy_YieldPriorityYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321eb0
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
