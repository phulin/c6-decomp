#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotion
namespace GameCore::Definition {
class GovernorPromotion : public GameCore::Definition::IProperties {
public:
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
    // XP2 declaration 0x2119360  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21195c0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c600  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2b0d850  stock definition
    bool IsBaseAbility() const;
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
    // XP2 declaration 0x21d5cd0  stock definition
    const GameCore::Definition::GovernorReferenceCollection & GetGovernorCollection() const;
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x2b0d910  stock definition
    const GameCore::Definition::GovernorPromotionReferenceCollection & GetPrereqGovernorPromotions() const;
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GovernorPromotionTypeHash;  // offset 0x18
    int32 m_Column;  // offset 0x1c
    int32 m_Level;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_GovernorPromotionType;  // offset 0x30
    String::Basic m_Name;  // offset 0x38
    bool m_BaseAbility : 1;  // offset 0x40
    GameCore::Definition::GovernorReferenceCollection m_GovernorCollection;  // offset 0x48
    GameCore::Definition::GovernorPromotionReferenceCollection m_PrereqGovernorPromotions;  // offset 0x60
};
}
#endif // XP2 scaffold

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
