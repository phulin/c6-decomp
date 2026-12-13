#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTrait
namespace GameCore::Definition {
class LeaderTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223e040
    LeaderTrait();
    // XP2 declaration 0x227dc30
    // XP2 declaration 0x227dc60
    virtual ~LeaderTrait();  // virtual slot 0
    // No separate body
    LeaderTrait(const GameCore::Definition::LeaderTrait &);
    // No separate body
    LeaderTrait(GameCore::Definition::LeaderTrait &&);
    // No separate body
    GameCore::Definition::LeaderTrait & operator=(const GameCore::Definition::LeaderTrait &);
    // No separate body
    GameCore::Definition::LeaderTrait & operator=(GameCore::Definition::LeaderTrait &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e0a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e32a0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x22016b0
    void SetLeaderType(const char * leaderType);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x22016d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231cd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_LeaderType;  // offset 0x18
    String::Basic m_TraitType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::LeaderTraitCollectionBuilder
namespace GameCore::Definition {
class LeaderTraitCollectionBuilder {
public:
    // XP2 declaration 0x22016f0
    static GameCore::Definition::LeaderTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22017a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
