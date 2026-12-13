#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::VotingBlocker
namespace GameCore::Definition {
class VotingBlocker : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2277840
    VotingBlocker();
    // XP2 declaration 0x2281d50
    // XP2 declaration 0x2281d80
    virtual ~VotingBlocker();  // virtual slot 0
    // No separate body
    VotingBlocker(const GameCore::Definition::VotingBlocker &);
    // No separate body
    VotingBlocker(GameCore::Definition::VotingBlocker &&);
    // No separate body
    GameCore::Definition::VotingBlocker & operator=(const GameCore::Definition::VotingBlocker &);
    // No separate body
    GameCore::Definition::VotingBlocker & operator=(GameCore::Definition::VotingBlocker &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22778a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2318910
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2051360
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f3b0
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221f210
    void SetDescription(const char * description);
    // XP2 declaration 0x2038ed0
    bool IsNoDownvote() const;
    // XP2 declaration 0x22778b0
    void SetIsNoDownvote(bool noDownvote);
    // XP2 declaration 0x2038ee0
    bool IsNoUpvote() const;
    // XP2 declaration 0x22778c0
    void SetIsNoUpvote(bool noUpvote);
    // No separate body
    const char * GetVotingBlockerType() const;
    // No separate body
    uint32 GetVotingBlockerTypeHash() const;
    // XP2 declaration 0x221f230
    void SetVotingBlockerType(const char * votingBlockerType);
    // XP2 declaration 0x231f380
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_VotingBlockerTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_VotingBlockerType;  // offset 0x28
    bool m_NoDownvote : 1;  // offset 0x30
    bool m_NoUpvote : 1;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::VotingBlockerCollectionBuilder
namespace GameCore::Definition {
class VotingBlockerCollectionBuilder {
public:
    // XP2 declaration 0x221f270
    static GameCore::Definition::VotingBlocker * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f360
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
