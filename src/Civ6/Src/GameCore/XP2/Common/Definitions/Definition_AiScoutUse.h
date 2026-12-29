#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class AiScoutUse final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ScoutUseTypeHash;
    ::String::Basic m_ScoutUseType;
public:
    // XP2 declaration 0x2221810
    AiScoutUse() = default;
    // XP2 declaration 0x2278510
    // XP2 declaration 0x2278540
    AiScoutUse(const GameCore::Definition::AiScoutUse &);
    AiScoutUse(GameCore::Definition::AiScoutUse &&);
    GameCore::Definition::AiScoutUse & operator=(const GameCore::Definition::AiScoutUse &);
    GameCore::Definition::AiScoutUse & operator=(GameCore::Definition::AiScoutUse &&);
    // XP2 declaration 0x210f9c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2221850
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210f9b0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a9a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2151410
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ab80
    const char * GetTypeName() const;
    const char * GetScoutUseType() const;
    uint32 GetScoutUseTypeHash() const;
    // XP2 declaration 0x21e8cf0
    void SetScoutUseType(const char * scoutUseType);
    // XP2 declaration 0x231ab50
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiScoutUse; }

namespace GameCore::Definition {

class AiScoutUseCollectionBuilder {
public:
    // XP2 declaration 0x21e8d30
    static GameCore::Definition::AiScoutUse * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8db0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8dc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
