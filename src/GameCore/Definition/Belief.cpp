#include "String/BasicT.inl"
#include "GameCore/Definition/Belief.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Belief.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char * beliefType) {
    if (beliefType) {
        m_BeliefType = beliefType;
        m_BeliefTypeHash = GameCore::Utilities::MakeHash(beliefType);
    } else {
        m_BeliefType.Empty();
        m_BeliefTypeHash = 0;
    }
}















} // namespace GameCore::Definition
