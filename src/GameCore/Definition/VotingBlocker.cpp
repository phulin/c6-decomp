#include "GameCore/Definition/VotingBlocker.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f210
void VotingBlocker::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221f230
void VotingBlocker::SetVotingBlockerType(const char* votingBlockerType) {
    m_VotingBlockerType = votingBlockerType ? votingBlockerType : "";
    m_VotingBlockerTypeHash = votingBlockerType ? GameCore::Utilities::MakeHash(votingBlockerType) : 0;
}

// Linux XP2 RVA 0x2277840
VotingBlocker::VotingBlocker() = default;

// Linux XP2 RVA 0x2281d50
// Linux XP2 RVA 0x2281d80
VotingBlocker::~VotingBlocker() = default;

// Linux XP2 RVA 0x231f380
void VotingBlocker::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f3b0
const char* VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22778a0
    void VotingBlocker::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2318910
    void VotingBlocker::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2051360
    [[nodiscard]] std::uint32_t VotingBlocker::GetTypeHash() const { return m_VotingBlockerTypeHash; }

    // Linux XP2 RVA 0x2038ed0
    [[nodiscard]] bool VotingBlocker::IsNoDownvote() const { return m_NoDownvote; }

    // Linux XP2 RVA 0x22778b0
    void VotingBlocker::SetIsNoDownvote(bool noDownvote) { m_NoDownvote = noDownvote; }

    // Linux XP2 RVA 0x2038ee0
    [[nodiscard]] bool VotingBlocker::IsNoUpvote() const { return m_NoUpvote; }

    // Linux XP2 RVA 0x22778c0
    void VotingBlocker::SetIsNoUpvote(bool noUpvote) { m_NoUpvote = noUpvote; }

}
