#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char* strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.reset();
}

// Linux XP2 RVA 0x2219220
void Strategy_YieldPriority::SetYieldType(const char* yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.reset();
}

// Linux XP2 RVA 0x22706d0
Strategy_YieldPriority::Strategy_YieldPriority() = default;

// Linux XP2 RVA 0x22809b0
// Linux XP2 RVA 0x22809f0
Strategy_YieldPriority::~Strategy_YieldPriority() = default;

// XP2 pending 0x231e7a0
void Strategy_YieldPriority::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e7a0: ret
    */
    xp2::unimplemented(0x231e7a0);
}

} // namespace GameCore::Definition
