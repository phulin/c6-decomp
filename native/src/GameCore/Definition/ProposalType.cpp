#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ProposalType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2244170
void GameCore::Definition::ProposalType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2244180
void GameCore::Definition::ProposalType::SetIsBigVersion(bool bigVersion) {
    this->m_BigVersion = bigVersion;
}

// Linux XP2 RVA 0x22441a0
void GameCore::Definition::ProposalType::SetSort(int32 sort) {
    this->m_Sort = sort;
}

// Linux XP2 RVA 0x22f4900
void GameCore::Definition::ProposalType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f4e30
uint32 GameCore::Definition::ProposalType::GetTypeHash() const {
    return m_ProposalTypeHash;
}

// Linux XP2 RVA 0x27ba8a0
uint32 GameCore::Definition::ProposalType::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207660
void ProposalType::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2207680
void ProposalType::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22076a0
void ProposalType::SetProposalType(const char * proposalType) {
    if (proposalType) m_ProposalType = proposalType;
    else m_ProposalType.Clear();
    m_ProposalTypeHash = proposalType ? GameCore::Utilities::MakeHash(proposalType) : 0;
}

// Linux XP2 RVA 0x231d760
void ProposalType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d790
const char * ProposalType::GetTypeName() const {
    return m_ProposalType ? m_ProposalType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x22440e0
ProposalType::ProposalType() = default;

// Linux XP2 RVA 0x227efa0
// Linux XP2 RVA 0x227efe0
ProposalType::~ProposalType() = default;

// Linux XP2 RVA 0x2244190
void ProposalType::SetIcon(const GameCore::Optional<int> & icon) {
    m_Icon = icon;
}

} // namespace GameCore::Definition
