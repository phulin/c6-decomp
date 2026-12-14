#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207540
void ProposalBlocker::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2207560
void ProposalBlocker::SetProposalBlockerType(const char* proposalBlockerType) {
    m_ProposalBlockerType = proposalBlockerType ? proposalBlockerType : "";
    m_ProposalBlockerTypeHash = proposalBlockerType ? GameCore::Utilities::MakeHash(proposalBlockerType) : 0;
}

// Linux XP2 RVA 0x2244070
ProposalBlocker::ProposalBlocker() = default;

// Linux XP2 RVA 0x227ef50
// Linux XP2 RVA 0x227ef80
ProposalBlocker::~ProposalBlocker() = default;

// Linux XP2 RVA 0x231d700
void ProposalBlocker::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d730
const char* ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}

} // namespace GameCore::Definition
