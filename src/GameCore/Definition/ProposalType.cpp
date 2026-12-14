#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207660
void ProposalType::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2207680
void ProposalType::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22076a0
void ProposalType::SetProposalType(const char* proposalType) {
    if (proposalType) m_ProposalType = proposalType;
    else m_ProposalType.reset();
    m_ProposalTypeHash = proposalType ? GameCore::Utilities::MakeHash(proposalType) : 0;
}

// Linux XP2 RVA 0x22440e0
ProposalType::ProposalType() = default;

// Linux XP2 RVA 0x227efa0
// Linux XP2 RVA 0x227efe0
ProposalType::~ProposalType() = default;

// Linux XP2 RVA 0x231d760
void ProposalType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d790
const char* ProposalType::GetTypeName() const {
    return m_ProposalType ? m_ProposalType->c_str() : nullptr;
}

} // namespace GameCore::Definition
