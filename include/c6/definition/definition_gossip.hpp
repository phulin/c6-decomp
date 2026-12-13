#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Gossip
namespace GameCore::Definition {
class Gossip : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2235c10
    Gossip();
    // XP2 declaration 0x227c460
    // XP2 declaration 0x227c4a0
    virtual ~Gossip();  // virtual slot 0
    // No separate body
    Gossip(const GameCore::Definition::Gossip &);
    // No separate body
    Gossip(GameCore::Definition::Gossip &&);
    // No separate body
    GameCore::Definition::Gossip & operator=(const GameCore::Definition::Gossip &);
    // No separate body
    GameCore::Definition::Gossip & operator=(GameCore::Definition::Gossip &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235ca0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295be20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d0ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d11d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c2f0
    const char * GetTypeName() const;
    // XP2 declaration 0x295be30
    const char * GetDescription() const;
    // XP2 declaration 0x21fa680
    void SetDescription(const char * description);
    // XP2 declaration 0x29c43c0
    int32 GetErasUntilObsolete() const;
    // XP2 declaration 0x2235cb0
    void SetErasUntilObsolete(int32 erasUntilObsolete);
    // XP2 declaration 0x29b3620
    bool IsFilter() const;
    // XP2 declaration 0x2235cc0
    void SetIsFilter(bool filter);
    // No separate body
    const char * GetGossipType() const;
    // XP2 declaration 0x29b3630
    uint32 GetGossipTypeHash() const;
    // XP2 declaration 0x21fa6e0
    void SetGossipType(const char * gossipType);
    // No separate body
    const char * GetGroupType() const;
    // No separate body
    uint32 GetGroupTypeHash() const;
    // XP2 declaration 0x21fa720
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x29c5610
    int32 GetLevelRequired() const;
    // XP2 declaration 0x2235cd0
    void SetLevelRequired(int32 levelRequired);
    // No separate body
    const char * GetMessageA() const;
    // XP2 declaration 0x21fa7a0
    void SetMessage(const char * message);
    // XP2 declaration 0x2756e30
    int32 GetVisibilityLevel() const;
    // XP2 declaration 0x2235ce0
    void SetVisibilityLevel(int32 visibilityLevel);
    // XP2 declaration 0x231c2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GossipTypeHash;  // offset 0x18
    uint32 m_GroupTypeHash;  // offset 0x1c
    int32 m_ErasUntilObsolete;  // offset 0x20
    int32 m_LevelRequired;  // offset 0x24
    int32 m_VisibilityLevel;  // offset 0x28
    String::Basic m_GossipType;  // offset 0x30
    String::Basic m_Message;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GroupType;  // offset 0x50
    bool m_Filter : 1;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GossipCollectionBuilder
namespace GameCore::Definition {
class GossipCollectionBuilder {
public:
    // XP2 declaration 0x21fa7c0
    static GameCore::Definition::Gossip * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa970
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
