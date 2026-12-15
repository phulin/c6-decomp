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

// Linux XP2 RVA 0x231aac0
void AiList::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282ee0
    [[nodiscard]] std::int32_t AiList::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22215a0
    void AiList::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a8f60
    void AiList::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2282f60
    void AiList::SetMaxDifficultyReference(const Difficulty* maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }

    // Linux XP2 RVA 0x2282f90
    void AiList::SetMinDifficultyReference(const Difficulty* minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

    [[nodiscard]] const Difficulty* AiList::max_difficulty_reference() const { return m_MaxDifficultyReference; }

    [[nodiscard]] const Difficulty* AiList::min_difficulty_reference() const { return m_MinDifficultyReference; }

}
