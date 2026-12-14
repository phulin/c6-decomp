#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x22363d0
    static void Construct();
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236430
    void SetSorting(int32_t sorting);
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    void Destruct();
    // XP2 declaration 0x2284450
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
};
}
