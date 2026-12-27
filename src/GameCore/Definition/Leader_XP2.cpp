#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Leader_XP2.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x22017b0
void Leader_XP2::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22017f0
void Leader_XP2::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) m_MinorCivBonusType = minorCivBonusType;
    else m_MinorCivBonusType.Clear();
}



// Linux XP2 RVA 0x231cd20
const char * Leader_XP2::GetTypeName() const {
    return m_LeaderType.c_str();
}





} // namespace GameCore::Definition
