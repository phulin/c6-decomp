#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Gossip; }

namespace GameCore::Definition {

class GossipCollectionBuilder {
public:
    // XP2 declaration 0x21fa7c0
    static GameCore::Definition::Gossip * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa970
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2756e30
inline int32 Gossip::GetVisibilityLevel() const {
    return m_VisibilityLevel;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Gossip::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Gossip::SetErasUntilObsolete(int32 erasUntilObsolete) {
    this->m_ErasUntilObsolete = erasUntilObsolete;
}
inline void GameCore::Definition::Gossip::SetIsFilter(bool filter) {
    this->m_Filter = filter;
}
inline void GameCore::Definition::Gossip::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}
inline void GameCore::Definition::Gossip::SetVisibilityLevel(int32 visibilityLevel) {
    this->m_VisibilityLevel = visibilityLevel;
}
inline void GameCore::Definition::Gossip::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Gossip::GetTypeHash() const {
    return m_GossipTypeHash;
}
inline uint32 GameCore::Definition::Gossip::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline bool GameCore::Definition::Gossip::IsFilter() const {
    return m_Filter;
}
inline uint32 GameCore::Definition::Gossip::GetGossipTypeHash() const {
    return m_GossipTypeHash;
}
inline int32 GameCore::Definition::Gossip::GetErasUntilObsolete() const {
    return m_ErasUntilObsolete;
}
inline int32 GameCore::Definition::Gossip::GetLevelRequired() const {
    return m_LevelRequired;
}

namespace GameCore::Definition {
inline void Gossip::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Gossip::GetTypeName() const {
    return m_GossipType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Gossip::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
