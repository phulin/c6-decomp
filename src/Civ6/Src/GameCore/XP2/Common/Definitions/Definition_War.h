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

class War final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_WarTypeHash;
    ::String::Basic m_WarType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
public:
    // XP2 declaration 0x22779e0
    War() = default;
    // XP2 declaration 0x2281df0
    // XP2 declaration 0x2281e30
    War(const GameCore::Definition::War &);
    War(GameCore::Definition::War &&);
    GameCore::Definition::War & operator=(const GameCore::Definition::War &);
    GameCore::Definition::War & operator=(GameCore::Definition::War &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277a60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d020
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2319130
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2319660
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f410
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221f5b0
    void SetDescription(const char * description);
    const char * GetName() const;
    // XP2 declaration 0x221f610
    void SetName(const char * name);
    const char * GetWarType() const;
    // XP2 declaration 0x2c6db10
    uint32 GetWarTypeHash() const;
    // XP2 declaration 0x221f670
    void SetWarType(const char * warType);
    // XP2 declaration 0x231f3e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class War; }

namespace GameCore::Definition {

class WarCollectionBuilder {
public:
    // XP2 declaration 0x221f6b0
    static GameCore::Definition::War * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f7b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f7c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
