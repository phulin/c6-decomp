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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2244170
    void ProposalType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f4900
    void ProposalType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22f4e30
    [[nodiscard]] std::uint32_t ProposalType::GetTypeHash() const { return m_ProposalTypeHash; }

    // Linux XP2 RVA 0x2244180
    void ProposalType::SetIsBigVersion(bool bigVersion) { m_BigVersion = bigVersion; }

    // Linux XP2 RVA 0x2244190
    void ProposalType::SetIcon(const std::optional<std::int32_t>& icon) { m_Icon = icon; }

    // Linux XP2 RVA 0x27ba8a0
    [[nodiscard]] std::uint32_t ProposalType::GetProposalTypeHash() const { return m_ProposalTypeHash; }

    // Linux XP2 RVA 0x22441a0
    void ProposalType::SetSort(std::int32_t sort) { m_Sort = sort; }

}
