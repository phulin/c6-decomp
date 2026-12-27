#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Gossip final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GossipTypeHash;
    uint32 m_GroupTypeHash;
    int32 m_ErasUntilObsolete;
    int32 m_LevelRequired;
    int32 m_VisibilityLevel;
    ::String::Basic m_GossipType;
    ::String::Basic m_Message;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GroupType;
    bool m_Filter : 1;
public:
    // XP2 declaration 0x2235c10
    Gossip() = default;
    // XP2 declaration 0x227c460
    // XP2 declaration 0x227c4a0
    virtual ~Gossip();
    Gossip(const GameCore::Definition::Gossip &);
    Gossip(GameCore::Definition::Gossip &&);
    GameCore::Definition::Gossip & operator=(const GameCore::Definition::Gossip &);
    GameCore::Definition::Gossip & operator=(GameCore::Definition::Gossip &&);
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
    const char * GetGossipType() const;
    // XP2 declaration 0x29b3630
    uint32 GetGossipTypeHash() const;
    // XP2 declaration 0x21fa6e0
    void SetGossipType(const char * gossipType);
    const char * GetGroupType() const;
    uint32 GetGroupTypeHash() const;
    // XP2 declaration 0x21fa720
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x29c5610
    int32 GetLevelRequired() const;
    // XP2 declaration 0x2235cd0
    void SetLevelRequired(int32 levelRequired);
    const char * GetMessageA() const;
    // XP2 declaration 0x21fa7a0
    void SetMessage(const char * message);
    // XP2 declaration 0x2756e30
    int32 GetVisibilityLevel() const;
    // XP2 declaration 0x2235ce0
    void SetVisibilityLevel(int32 visibilityLevel);
    // XP2 declaration 0x231c2c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
