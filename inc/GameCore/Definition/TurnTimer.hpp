#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TurnTimer final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TurnTimerTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_TurnTimerType;
public:
    // XP2 declaration 0x2273220
    TurnTimer() = default;
    // XP2 declaration 0x22810e0
    // XP2 declaration 0x2281120
    virtual ~TurnTimer();
    TurnTimer(const GameCore::Definition::TurnTimer &);
    TurnTimer(GameCore::Definition::TurnTimer &&);
    GameCore::Definition::TurnTimer & operator=(const GameCore::Definition::TurnTimer &);
    GameCore::Definition::TurnTimer & operator=(GameCore::Definition::TurnTimer &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22732a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230e680
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230ebb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec10
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221aca0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c85530
    const char * GetName() const;
    // XP2 declaration 0x221acc0
    void SetName(const char * name);
    const char * GetTurnTimerType() const;
    uint32 GetTurnTimerTypeHash() const;
    // XP2 declaration 0x221ace0
    void SetTurnTimerType(const char * turnTimerType);
    // XP2 declaration 0x231ebe0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
