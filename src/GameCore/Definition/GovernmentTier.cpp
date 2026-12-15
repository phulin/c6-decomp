#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char* tierType) {
    m_TierType = tierType ? tierType : "";
    m_TierTypeHash = tierType ? GameCore::Utilities::MakeHash(tierType) : 0;
}

// Linux XP2 RVA 0x22363d0
GovernmentTier::GovernmentTier() = default;

// Linux XP2 RVA 0x227c650
// Linux XP2 RVA 0x227c680
GovernmentTier::~GovernmentTier() = default;

// Linux XP2 RVA 0x231c460
void GovernmentTier::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c490
const char* GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284450
    [[nodiscard]] std::int32_t GovernmentTier::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2236420
    void GovernmentTier::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d3840
    void GovernmentTier::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2236430
    void GovernmentTier::SetSorting(std::int32_t sorting) { m_Sorting = sorting; }

    // Linux XP2 RVA 0x2294e10
    void GovernmentTier::SetGovernmentsOfTier(GovernmentReferenceCollection&& governmentsOfTier) { m_GovernmentsOfTier = std::move(governmentsOfTier); }

    // Linux XP2 RVA 0x2a81540
    [[nodiscard]] const DefinitionReferenceCollection<Government>& GovernmentTier::GetGovernmentsOfTier() const { return m_GovernmentsOfTier; }

    // Linux XP2 RVA 0x2a80930
    [[nodiscard]] std::uint32_t GovernmentTier::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x285fc50
    [[nodiscard]] std::int32_t GovernmentTier::GetSorting() const { return m_Sorting; }

    // Linux XP2 RVA 0x2849d00
    [[nodiscard]] std::uint32_t GovernmentTier::GetTierTypeHash() const { return m_TierTypeHash; }

    // Linux XP2 RVA 0x22d3d70
    [[nodiscard]] std::uint32_t GovernmentTier::GetTypeHash() const { return m_TierTypeHash; }

}
