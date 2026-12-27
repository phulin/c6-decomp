#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "au/GameCore/Definition/Strategy_YieldPriority.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char * strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.Clear();
}

// Linux XP2 RVA 0x2219220
void Strategy_YieldPriority::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}









} // namespace GameCore::Definition
