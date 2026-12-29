#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2239640
    GreatWork_YieldChange() = default;
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    GreatWork_YieldChange(const GameCore::Definition::GreatWork_YieldChange &);
    GreatWork_YieldChange(GameCore::Definition::GreatWork_YieldChange &&);
    GameCore::Definition::GreatWork_YieldChange & operator=(const GameCore::Definition::GreatWork_YieldChange &);
    GameCore::Definition::GreatWork_YieldChange & operator=(GameCore::Definition::GreatWork_YieldChange &&);
    // XP2 declaration 0x22965a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22396a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da3b0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fe280
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x20592f0
    int32 GetYieldChange() const;
    // XP2 declaration 0x22396b0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21fe2a0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2059300
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2296a30
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c850
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_YieldChange; }

namespace GameCore::Definition {

class GreatWork_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21fe2c0
    static GameCore::Definition::GreatWork_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe390
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
