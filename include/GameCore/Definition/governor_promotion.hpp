#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Column{};
    std::int32_t m_Level{};

    // Linux XP2 RVA 0x2294fd0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2236d60
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d5bd0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2236d70
    void SetIsBaseAbility(bool baseAbility) { m_BaseAbility = baseAbility; }
    // Linux XP2 RVA 0x2236d80
    void SetColumn(std::int32_t column) { m_Column = column; }
    // Linux XP2 RVA 0x2dcec20
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }
    // Linux XP2 RVA 0x21d5d10
    [[nodiscard]] std::int32_t GetLevel() const { return m_Level; }
    // Linux XP2 RVA 0x2236d90
    void SetLevel(std::int32_t level) { m_Level = level; }
    // Linux XP2 RVA 0x2295920
    void SetGovernorCollection(GovernorReferenceCollection&& governorCollection) { m_GovernorCollection = std::move(governorCollection); }
    // Linux XP2 RVA 0x22959e0
    void SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection&& prereqGovernorPromotions) { m_PrereqGovernorPromotions = std::move(prereqGovernorPromotions); }

    std::string m_GovernorPromotionType{};
    bool m_BaseAbility{};
    DefinitionReferenceCollection<Governor> m_GovernorCollection{};
    DefinitionReferenceCollection<GovernorPromotion> m_PrereqGovernorPromotions{};

    // Linux XP2 RVA 0x21d5cd0
    [[nodiscard]] const DefinitionReferenceCollection<Governor>& GetGovernorCollection() const { return m_GovernorCollection; }
    // Linux XP2 RVA 0x2b0d910
    [[nodiscard]] const DefinitionReferenceCollection<GovernorPromotion>& GetPrereqGovernorPromotions() const { return m_PrereqGovernorPromotions; }
    // Linux XP2 RVA 0x231c600
    [[nodiscard]] const char* GetTypeName() const { return m_GovernorPromotionType.c_str(); }
    // Linux XP2 RVA 0x2b0d850
    [[nodiscard]] bool IsBaseAbility() const { return m_BaseAbility; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2119360
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21195c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorPromotionTypeHash; }

    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x2236cd0
    static void Construct();
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    void Destruct();
    // XP2 declaration 0x231c5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
};
}
