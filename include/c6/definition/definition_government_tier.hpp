#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTier
    // XP2 declaration 0x22363d0
    GovernmentTier();
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    virtual ~GovernmentTier();  // virtual slot 0
    // No separate body
    GovernmentTier(const GameCore::Definition::GovernmentTier &);
    // No separate body
    GovernmentTier(GameCore::Definition::GovernmentTier &&);
    // No separate body
    GameCore::Definition::GovernmentTier & operator=(const GameCore::Definition::GovernmentTier &);
    // No separate body
    GameCore::Definition::GovernmentTier & operator=(GameCore::Definition::GovernmentTier &&);
    // XP2 declaration 0x2284450
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
    // XP2 declaration 0x2236430
    void SetSorting(int32 sorting);
    // No separate body
    const char * GetTierType() const;
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x231c460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_TierType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierCollectionBuilder
namespace GameCore::Definition {
class GovernmentTierCollectionBuilder {
public:
    // XP2 declaration 0x21fb0b0
    static GameCore::Definition::GovernmentTier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb160
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder
namespace GameCore::Definition {
class GovernmentTierGovernmentsOfTierPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};
}
#endif // XP2 scaffold
