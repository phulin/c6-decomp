#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~GovernmentSlot();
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
