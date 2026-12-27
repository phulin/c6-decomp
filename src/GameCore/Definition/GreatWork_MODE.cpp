#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_MODE.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.Clear();
    m_RequiredGovernorHash = requiredGovernor ? GameCore::Utilities::MakeHash(requiredGovernor) : 0;
}



// Linux XP2 RVA 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}



} // namespace GameCore::Definition
