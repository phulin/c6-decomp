#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotion
    // XP2 declaration 0x2236cd0
    GovernorPromotion();
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    virtual ~GovernorPromotion();  // virtual slot 0
    // No separate body
    GovernorPromotion(const GameCore::Definition::GovernorPromotion &);
    // No separate body
    GovernorPromotion(GameCore::Definition::GovernorPromotion &&);
    // No separate body
    GameCore::Definition::GovernorPromotion & operator=(const GameCore::Definition::GovernorPromotion &);
    // No separate body
    GameCore::Definition::GovernorPromotion & operator=(GameCore::Definition::GovernorPromotion &&);
    // XP2 declaration 0x2294fd0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236d60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2236d70
    void SetIsBaseAbility(bool baseAbility);
    // No separate body
    int32 GetColumn() const;
    // XP2 declaration 0x2236d80
    void SetColumn(int32 column);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x2dcec20
    uint32 GetGovernorPromotionTypeHash() const;
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21d5d10
    int32 GetLevel() const;
    // XP2 declaration 0x2236d90
    void SetLevel(int32 level);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_Column;  // offset 0x1c
    int32 m_Level;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_Name;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionCollectionBuilder
namespace GameCore::Definition {
class GovernorPromotionCollectionBuilder {
public:
    // XP2 declaration 0x21fb9c0
    static GameCore::Definition::GovernorPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbae0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbaf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder
namespace GameCore::Definition {
class GovernorPromotionGovernorCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor> > {
public:
    // XP2 declaration 0x2295630
    static const char * GetPropertySql();
    // XP2 declaration 0x22956e0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder
namespace GameCore::Definition {
class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> > {
public:
    // XP2 declaration 0x22959c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22959d0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};
}
#endif // XP2 scaffold
