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
    virtual ~Unit_RebellionTag();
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
