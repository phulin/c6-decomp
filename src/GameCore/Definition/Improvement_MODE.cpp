#include "GameCore/Definition/Improvement_MODE.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement_MODE.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x2200150
void Improvement_MODE::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}



} // namespace GameCore::Definition
