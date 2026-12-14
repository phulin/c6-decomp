#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernmentTier : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TierTypeHash{};
    std::int32_t m_Sorting{};
    std::string m_TierType{};
    DefinitionReferenceCollection<Government> m_GovernmentsOfTier{};

    // Linux XP2 RVA 0x2284450
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2236420
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d3840
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2236430
    void SetSorting(std::int32_t sorting) { m_Sorting = sorting; }
    // Linux XP2 RVA 0x2294e10
    void SetGovernmentsOfTier(GovernmentReferenceCollection&& governmentsOfTier) { m_GovernmentsOfTier = std::move(governmentsOfTier); }

    // Linux XP2 RVA 0x2a81540
    [[nodiscard]] const DefinitionReferenceCollection<Government>& GetGovernmentsOfTier() const { return m_GovernmentsOfTier; }

    // Linux XP2 RVA 0x2a80930
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x285fc50
    [[nodiscard]] std::int32_t GetSorting() const { return m_Sorting; }
    // Linux XP2 RVA 0x2849d00
    [[nodiscard]] std::uint32_t GetTierTypeHash() const { return m_TierTypeHash; }
    // Linux XP2 RVA 0x22d3d70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TierTypeHash; }

    void SetTierType(const char * tierType);
    GovernmentTier();
    ~GovernmentTier() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
