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

class Unit_RebellionTag final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_NumCreated;
    int32 m_RebellionLevel;
    ::String::Basic m_Tag;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ForbiddenTag;
public:
    // XP2 declaration 0x2277290
    Unit_RebellionTag() = default;
    // XP2 declaration 0x2281b30
    // XP2 declaration 0x2281b60
    Unit_RebellionTag(const GameCore::Definition::Unit_RebellionTag &);
    Unit_RebellionTag(GameCore::Definition::Unit_RebellionTag &&);
    GameCore::Definition::Unit_RebellionTag & operator=(const GameCore::Definition::Unit_RebellionTag &);
    GameCore::Definition::Unit_RebellionTag & operator=(GameCore::Definition::Unit_RebellionTag &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22772f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23109f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2879380
    const char * GetForbiddenTag() const;
    // XP2 declaration 0x221e590
    void SetForbiddenTag(const char * forbiddenTag);
    // XP2 declaration 0x2879360
    int32 GetNumCreated() const;
    // XP2 declaration 0x2277300
    void SetNumCreated(int32 numCreated);
    // XP2 declaration 0x2879350
    int32 GetRebellionLevel() const;
    // XP2 declaration 0x2277310
    void SetRebellionLevel(int32 rebellionLevel);
    // XP2 declaration 0x2879370
    const char * GetTag() const;
    // XP2 declaration 0x221e5f0
    void SetTag(const char * tag);
    // XP2 declaration 0x231ed80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_RebellionTag; }

namespace GameCore::Definition {

class Unit_RebellionTagCollectionBuilder {
public:
    // XP2 declaration 0x221e610
    static GameCore::Definition::Unit_RebellionTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e710
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e720
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_RebellionTag::SetNumCreated(int32 numCreated) {
    this->m_NumCreated = numCreated;
}
inline void GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int32 rebellionLevel) {
    this->m_RebellionLevel = rebellionLevel;
}
inline void GameCore::Definition::Unit_RebellionTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Unit_RebellionTag::GetRebellionLevel() const {
    return m_RebellionLevel;
}
inline int32 GameCore::Definition::Unit_RebellionTag::GetNumCreated() const {
    return m_NumCreated;
}

namespace GameCore::Definition {
inline void Unit_RebellionTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Unit_RebellionTag::GetTag() const { return m_Tag.c_str(); }
}
namespace GameCore::Definition {
inline const char * Unit_RebellionTag::GetForbiddenTag() const { return m_ForbiddenTag.IsValid() ? m_ForbiddenTag.Get().c_str() : nullptr; }
}
