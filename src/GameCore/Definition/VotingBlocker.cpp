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
