#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Strategy_YieldPriority; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e80
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
