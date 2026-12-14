#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentTier : public IProperties {
public:
    DefinitionReferenceCollection<Government> m_GovernmentsOfTier{};

    // Linux XP2 RVA 0x2a81540
    [[nodiscard]] const DefinitionReferenceCollection<Government>& GetGovernmentsOfTier() const { return m_GovernmentsOfTier; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TierTypeHash{};
    std::int32_t m_Sorting{};

    // Linux XP2 RVA 0x2a80930
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x285fc50
    [[nodiscard]] std::int32_t GetSorting() const { return m_Sorting; }
    // Linux XP2 RVA 0x2849d00
    [[nodiscard]] std::uint32_t GetTierTypeHash() const { return m_TierTypeHash; }
    // Linux XP2 RVA 0x22d3d70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TierTypeHash; }

};
}
