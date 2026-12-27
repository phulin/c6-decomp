#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Policy_GovernmentExclusive_XP2.cpp.h"





namespace GameCore::Definition {

// Linux XP2 RVA 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char * governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.Clear();
}

// Linux XP2 RVA 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char * policyType) {
    if (policyType) m_PolicyType = policyType;
    else m_PolicyType.Clear();
}









} // namespace GameCore::Definition
