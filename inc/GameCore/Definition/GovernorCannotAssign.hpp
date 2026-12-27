#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorCannotAssign final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorTypeHash;
    ::String::Basic m_GovernorType;
    bool m_CannotAssign : 1;
public:
    // XP2 declaration 0x2236c00
    GovernorCannotAssign() = default;
    // XP2 declaration 0x227c850
    // XP2 declaration 0x227c880
    virtual ~GovernorCannotAssign();
    GovernorCannotAssign(const GameCore::Definition::GovernorCannotAssign &);
    GovernorCannotAssign(GameCore::Definition::GovernorCannotAssign &&);
    GameCore::Definition::GovernorCannotAssign & operator=(const GameCore::Definition::GovernorCannotAssign &);
    GameCore::Definition::GovernorCannotAssign & operator=(GameCore::Definition::GovernorCannotAssign &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236c40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d50b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d7130
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c590
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5c90
    bool IsCannotAssign() const;
    // XP2 declaration 0x2236c50
    void SetIsCannotAssign(bool cannotAssign);
    const char * GetGovernorType() const;
    // XP2 declaration 0x242fac0
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fb740
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c560
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
