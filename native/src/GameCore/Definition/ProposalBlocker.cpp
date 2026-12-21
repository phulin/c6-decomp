#include "String/BasicT.inl"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22440d0
void GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f40d0
void GameCore::Definition::ProposalBlocker::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f4600
uint32 GameCore::Definition::ProposalBlocker::GetTypeHash() const {
    return m_ProposalBlockerTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207540
void ProposalBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2207560
void ProposalBlocker::SetProposalBlockerType(const char * proposalBlockerType) {
    if (proposalBlockerType) {
        m_ProposalBlockerType = proposalBlockerType;
        m_ProposalBlockerTypeHash = GameCore::Utilities::MakeHash(proposalBlockerType);
    } else {
        m_ProposalBlockerType.Empty();
        m_ProposalBlockerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d700
void ProposalBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d730
const char * ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}

// Linux XP2 RVA 0x2244070
ProposalBlocker::ProposalBlocker() = default;

// Linux XP2 RVA 0x227ef50
// Linux XP2 RVA 0x227ef80
ProposalBlocker::~ProposalBlocker() = default;

} // namespace GameCore::Definition
