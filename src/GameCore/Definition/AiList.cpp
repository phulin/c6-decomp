#include "GameCore/Definition/AiList.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd600
const char* AiList::GetListType() const {
    return m_ListType.c_str();
}

// Linux XP2 RVA 0x21dd610
const char* AiList::GetSystem() const {
    return m_System.c_str();
}

// Linux XP2 RVA 0x21e8850
void AiList::SetAgendaType(const char* agendaType) {
    if (agendaType) m_AgendaType = agendaType;
    else m_AgendaType.reset();
}

// Linux XP2 RVA 0x21e88b0
void AiList::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x21e8910
void AiList::SetListType(const char* listType) {
    m_ListType = listType ? listType : "";
}

// Linux XP2 RVA 0x21e8930
void AiList::SetMaxDifficulty(const char* maxDifficulty) {
    if (maxDifficulty) m_MaxDifficulty = maxDifficulty;
    else m_MaxDifficulty.reset();
}

// Linux XP2 RVA 0x21e8990
void AiList::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x21e89f0
void AiList::SetSystem(const char* system) {
    m_System = system ? system : "";
}

// Linux XP2 RVA 0x22214d0
AiList::AiList() = default;

// Linux XP2 RVA 0x2278440
// Linux XP2 RVA 0x22784a0
AiList::~AiList() = default;

// XP2 pending 0x231aac0
void AiList::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aac0: ret
    */
    xp2::unimplemented(0x231aac0);
}

} // namespace GameCore::Definition
