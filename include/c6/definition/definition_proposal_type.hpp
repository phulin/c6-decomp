#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ProposalType
namespace GameCore::Definition {
class ProposalType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22440e0
    ProposalType();
    // XP2 declaration 0x227efa0
    // XP2 declaration 0x227efe0
    virtual ~ProposalType();  // virtual slot 0
    // No separate body
    ProposalType(const GameCore::Definition::ProposalType &);
    // No separate body
    ProposalType(GameCore::Definition::ProposalType &&);
    // No separate body
    GameCore::Definition::ProposalType & operator=(const GameCore::Definition::ProposalType &);
    // No separate body
    GameCore::Definition::ProposalType & operator=(GameCore::Definition::ProposalType &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244170
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f4900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f4e30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d790
    const char * GetTypeName() const;
    // No separate body
    bool IsBigVersion() const;
    // XP2 declaration 0x2244180
    void SetIsBigVersion(bool bigVersion);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2207660
    void SetDescription(const char * description);
    // No separate body
    GameCore::Optional<int> GetIcon() const;
    // XP2 declaration 0x2244190
    void SetIcon(const GameCore::Optional<int> & icon);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x2207680
    void SetName(const char * name);
    // No separate body
    const char * GetProposalType() const;
    // XP2 declaration 0x27ba8a0
    uint32 GetProposalTypeHash() const;
    // XP2 declaration 0x22076a0
    void SetProposalType(const char * proposalType);
    // No separate body
    int32 GetSort() const;
    // XP2 declaration 0x22441a0
    void SetSort(int32 sort);
    // XP2 declaration 0x231d760
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ProposalTypeHash;  // offset 0x18
    int32 m_Sort;  // offset 0x1c
    GameCore::Optional<int> m_Icon;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_Name;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ProposalType;  // offset 0x38
    bool m_BigVersion : 1;  // offset 0x48
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProposalTypeCollectionBuilder
namespace GameCore::Definition {
class ProposalTypeCollectionBuilder {
public:
    // XP2 declaration 0x2207720
    static GameCore::Definition::ProposalType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22078a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22078b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
