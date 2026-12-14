#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotion : public IProperties {
public:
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

public:
    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21d5d10
    int32_t GetLevel() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x2236cd0
    static void Construct();
    // XP2 declaration 0x2236d60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236d70
    void SetIsBaseAbility(bool baseAbility);
    // XP2 declaration 0x2236d80
    void SetColumn(int32_t column);
    // XP2 declaration 0x2236d90
    void SetLevel(int32_t level);
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    void Destruct();
    // XP2 declaration 0x2294fd0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
    // XP2 declaration 0x2dcec20
    uint32_t GetGovernorPromotionTypeHash() const;
};
}
