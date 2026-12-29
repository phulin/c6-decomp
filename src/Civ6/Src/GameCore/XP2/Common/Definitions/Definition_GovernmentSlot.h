#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GovernmentSlot final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentSlotTypeHash;
    ::String::Basic m_GovernmentSlotType;
    ::String::Basic m_Name;
    bool m_AllowsAnyPolicy : 1;
public:
    // XP2 declaration 0x2236350
    GovernmentSlot() = default;
    // XP2 declaration 0x227c600
    // XP2 declaration 0x227c630
    GovernmentSlot(const GameCore::Definition::GovernmentSlot &);
    GovernmentSlot(GameCore::Definition::GovernmentSlot &&);
    GameCore::Definition::GovernmentSlot & operator=(const GameCore::Definition::GovernmentSlot &);
    GameCore::Definition::GovernmentSlot & operator=(GameCore::Definition::GovernmentSlot &&);
    // XP2 declaration 0x2294ee0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22363b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2036810
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d3030
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203c3e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2de0
    const char * GetTypeName() const;
    // XP2 declaration 0x203b490
    bool IsAllowsAnyPolicy() const;
    // XP2 declaration 0x22363c0
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy);
    const char * GetGovernmentSlotType() const;
    uint32 GetGovernmentSlotTypeHash() const;
    // XP2 declaration 0x21faf30
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x29c6000
    const char * GetName() const;
    // XP2 declaration 0x21faf70
    void SetName(const char * name);
    // XP2 declaration 0x231c430
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernmentSlot; }

namespace GameCore::Definition {

class GovernmentSlotCollectionBuilder {
public:
    // XP2 declaration 0x21faf90
    static GameCore::Definition::GovernmentSlot * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb060
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
