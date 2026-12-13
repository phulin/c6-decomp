#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2
namespace GameCore::Definition {
class DiplomaticAction_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222c580
    DiplomaticAction_XP2();
    // XP2 declaration 0x227a780
    // XP2 declaration 0x227a7c0
    virtual ~DiplomaticAction_XP2();  // virtual slot 0
    // No separate body
    DiplomaticAction_XP2(const GameCore::Definition::DiplomaticAction_XP2 &);
    // No separate body
    DiplomaticAction_XP2(GameCore::Definition::DiplomaticAction_XP2 &&);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP2 & operator=(const GameCore::Definition::DiplomaticAction_XP2 &);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP2 & operator=(GameCore::Definition::DiplomaticAction_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222c600
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bebc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bf0f0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b890
    const char * GetTypeName() const;
    // No separate body
    const char * GetDiplomaticActionType() const;
    // No separate body
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2fe0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x291cb00  stock definition
    int32 GetFavorCost() const;
    // XP2 declaration 0x222c610
    void SetFavorCost(int32 favorCost);
    // No separate body
    int32 GetGrievanceCost() const;
    // XP2 declaration 0x222c620
    void SetGrievanceCost(int32 grievanceCost);
    // XP2 declaration 0x2ab7f00  stock definition
    int32 GetGrievancesForRefusal() const;
    // XP2 declaration 0x222c630
    void SetGrievancesForRefusal(int32 grievancesForRefusal);
    // XP2 declaration 0x2ab88d0  stock definition
    int32 GetGrievancesPerIncursion() const;
    // XP2 declaration 0x222c640
    void SetGrievancesPerIncursion(int32 grievancesPerIncursion);
    // No separate body
    const char * GetPromiseType() const;
    // XP2 declaration 0x291caf0  stock definition
    uint32 GetPromiseTypeHash() const;
    // XP2 declaration 0x21f3020
    void SetPromiseType(const char * promiseType);
    // XP2 declaration 0x2ab70a0  stock definition
    const char * GetRequiredPromise() const;
    // XP2 declaration 0x2ab70d0  stock definition
    uint32 GetRequiredPromiseHash() const;
    // XP2 declaration 0x21f30a0
    void SetRequiredPromise(const char * requiredPromise);
    // XP2 declaration 0x231b860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_DiplomaticActionTypeHash;  // offset 0x18
    uint32 m_PromiseTypeHash;  // offset 0x1c
    uint32 m_RequiredPromiseHash;  // offset 0x20
    int32 m_FavorCost;  // offset 0x24
    int32 m_GrievanceCost;  // offset 0x28
    int32 m_GrievancesForRefusal;  // offset 0x2c
    int32 m_GrievancesPerIncursion;  // offset 0x30
    String::Basic m_DiplomaticActionType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PromiseType;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiredPromise;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2CollectionBuilder
namespace GameCore::Definition {
class DiplomaticAction_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f3120
    static GameCore::Definition::DiplomaticAction_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3290
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f32a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
