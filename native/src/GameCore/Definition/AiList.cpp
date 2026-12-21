#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AiList.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"

// Linux XP2 RVA 0x22215a0
void GameCore::Definition::AiList::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2282ee0
int32 GameCore::Definition::AiList::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a8f60
void GameCore::Definition::AiList::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd600
const char * AiList::GetListType() const {
    return m_ListType.c_str();
}

// Linux XP2 RVA 0x21dd610
const char * AiList::GetSystem() const {
    return m_System.c_str();
}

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

// Linux XP2 RVA 0x21e8910
void AiList::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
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

// Linux XP2 RVA 0x21e89f0
void AiList::SetSystem(const char * system) {
    if (system) {
        m_System = system;
    } else {
        m_System.Empty();
    }
}

// Linux XP2 RVA 0x2282f60
void AiList::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }

// Linux XP2 RVA 0x2282f90
void AiList::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

// Linux XP2 RVA 0x231aac0
void AiList::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22214d0
AiList::AiList() = default;

// Linux XP2 RVA 0x2278440
// Linux XP2 RVA 0x22784a0
AiList::~AiList() = default;

} // namespace GameCore::Definition
