#include "String/BasicT.inl"
#include "GameCore/Definition/BeliefClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BeliefClass.cpp.h"

















namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231af00
const char * BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}



} // namespace GameCore::Definition
