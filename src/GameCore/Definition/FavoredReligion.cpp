#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/FavoredReligion.cpp.h"





namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8740
void FavoredReligion::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21f87a0
void FavoredReligion::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}







} // namespace GameCore::Definition
