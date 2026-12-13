#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereq
namespace GameCore::Definition {
class GovernorPromotionPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22372f0
    GovernorPromotionPrereq();
    // XP2 declaration 0x227ca40
    // XP2 declaration 0x227ca70
    virtual ~GovernorPromotionPrereq();  // virtual slot 0
    // No separate body
    GovernorPromotionPrereq(const GameCore::Definition::GovernorPromotionPrereq &);
    // No separate body
    GovernorPromotionPrereq(GameCore::Definition::GovernorPromotionPrereq &&);
    // No separate body
    GameCore::Definition::GovernorPromotionPrereq & operator=(const GameCore::Definition::GovernorPromotionPrereq &);
    // No separate body
    GameCore::Definition::GovernorPromotionPrereq & operator=(GameCore::Definition::GovernorPromotionPrereq &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237350
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d6ef0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fbde0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // No separate body
    const char * GetPrereqGovernorPromotion() const;
    // XP2 declaration 0x21fbe00
    void SetPrereqGovernorPromotion(const char * prereqGovernorPromotion);
    // XP2 declaration 0x231c680
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorPromotionType;  // offset 0x18
    String::Basic m_PrereqGovernorPromotion;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereqCollectionBuilder
namespace GameCore::Definition {
class GovernorPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21fbe20
    static GameCore::Definition::GovernorPromotionPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbed0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
