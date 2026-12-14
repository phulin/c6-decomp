#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Gossip : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fa680
    void SetDescription(const char * description);
    // XP2 declaration 0x21fa6e0
    void SetGossipType(const char * gossipType);
    // XP2 declaration 0x21fa720
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x21fa7a0
    void SetMessage(const char * message);
    // XP2 declaration 0x2235c10
    Gossip();
    // XP2 declaration 0x2235ca0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235cb0
    void SetErasUntilObsolete(int32_t erasUntilObsolete);
    // XP2 declaration 0x2235cc0
    void SetIsFilter(bool filter);
    // XP2 declaration 0x2235cd0
    void SetLevelRequired(int32_t levelRequired);
    // XP2 declaration 0x2235ce0
    void SetVisibilityLevel(int32_t visibilityLevel);
    // XP2 declaration 0x227c460
    // XP2 declaration 0x227c4a0
    virtual ~Gossip();
    // XP2 declaration 0x22d0ca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22d11d0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c2f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2756e30
    int32_t GetVisibilityLevel() const;
    // XP2 declaration 0x295be20
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x295be30
    const char * GetDescription() const;
    // XP2 declaration 0x29b3620
    bool IsFilter() const;
    // XP2 declaration 0x29b3630
    uint32_t GetGossipTypeHash() const;
    // XP2 declaration 0x29c43c0
    int32_t GetErasUntilObsolete() const;
    // XP2 declaration 0x29c5610
    int32_t GetLevelRequired() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GossipTypeHash;  // 0x18
    uint32_t m_GroupTypeHash;  // 0x1c
    int32_t m_ErasUntilObsolete;  // 0x20
    int32_t m_LevelRequired;  // 0x24
    int32_t m_VisibilityLevel;  // 0x28
    String::Basic m_GossipType;  // 0x30
    String::Basic m_Message;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GroupType;  // 0x50
    bool m_Filter;  // 0x60
};

} // namespace xp2::GameCore::Definition
