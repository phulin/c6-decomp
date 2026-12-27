#include "GameCore/Definition/GreatWork_ImprovementType.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_ImprovementType.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Clear();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21fdde0
void GreatWork_ImprovementType::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Clear();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}



// Linux XP2 RVA 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}



} // namespace GameCore::Definition
