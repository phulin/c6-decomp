#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AiList.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "au/GameCore/Definition/AiList.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x21e8850
void AiList::SetAgendaType(const char * agendaType) {
    if (agendaType) m_AgendaType = agendaType;
    else m_AgendaType.Clear();
}

// Linux XP2 RVA 0x21e88b0
void AiList::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}



// Linux XP2 RVA 0x21e8930
void AiList::SetMaxDifficulty(const char * maxDifficulty) {
    if (maxDifficulty) m_MaxDifficulty = maxDifficulty;
    else m_MaxDifficulty.Clear();
}

// Linux XP2 RVA 0x21e8990
void AiList::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}











} // namespace GameCore::Definition
