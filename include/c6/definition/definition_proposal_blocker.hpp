#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ProposalBlocker
namespace GameCore::Definition {
class ProposalBlocker : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2244070
    ProposalBlocker();
    // XP2 declaration 0x227ef50
    // XP2 declaration 0x227ef80
    virtual ~ProposalBlocker();  // virtual slot 0
    // No separate body
    ProposalBlocker(const GameCore::Definition::ProposalBlocker &);
    // No separate body
    ProposalBlocker(GameCore::Definition::ProposalBlocker &&);
    // No separate body
    GameCore::Definition::ProposalBlocker & operator=(const GameCore::Definition::ProposalBlocker &);
    // No separate body
    GameCore::Definition::ProposalBlocker & operator=(GameCore::Definition::ProposalBlocker &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22440d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f40d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f4600
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d730
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2207540
    void SetDescription(const char * description);
    // No separate body
    const char * GetProposalBlockerType() const;
    // No separate body
    uint32 GetProposalBlockerTypeHash() const;
    // XP2 declaration 0x2207560
    void SetProposalBlockerType(const char * proposalBlockerType);
    // XP2 declaration 0x231d700
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ProposalBlockerTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_ProposalBlockerType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProposalBlockerCollectionBuilder
namespace GameCore::Definition {
class ProposalBlockerCollectionBuilder {
public:
    // XP2 declaration 0x22075a0
    static GameCore::Definition::ProposalBlocker * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207650
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
