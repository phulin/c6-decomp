#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionSet
namespace GameCore::Definition {
class GovernorPromotionSet : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2237360
    GovernorPromotionSet();
    // XP2 declaration 0x227ca90
    // XP2 declaration 0x227cac0
    virtual ~GovernorPromotionSet();  // virtual slot 0
    // No separate body
    GovernorPromotionSet(const GameCore::Definition::GovernorPromotionSet &);
    // No separate body
    GovernorPromotionSet(GameCore::Definition::GovernorPromotionSet &&);
    // No separate body
    GameCore::Definition::GovernorPromotionSet & operator=(const GameCore::Definition::GovernorPromotionSet &);
    // No separate body
    GameCore::Definition::GovernorPromotionSet & operator=(GameCore::Definition::GovernorPromotionSet &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22373c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d71f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGovernorPromotion() const;
    // XP2 declaration 0x21fbee0
    void SetGovernorPromotion(const char * governorPromotion);
    // No separate body
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fbf00
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c6b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorPromotion;  // offset 0x18
    String::Basic m_GovernorType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionSetCollectionBuilder
namespace GameCore::Definition {
class GovernorPromotionSetCollectionBuilder {
public:
    // XP2 declaration 0x21fbf20
    static GameCore::Definition::GovernorPromotionSet * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbfd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
