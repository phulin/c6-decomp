#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GameSpeed_Turn final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_MonthIncrement;
    int32 m_TurnsPerIncrement;
    ::String::Basic m_GameSpeedType;
    const GameCore::Definition::GameSpeed * m_GameSpeedReference;
public:
    // XP2 declaration 0x2235630
    GameSpeed_Turn() = default;
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    virtual ~GameSpeed_Turn();
    GameSpeed_Turn(const GameCore::Definition::GameSpeed_Turn &);
    GameSpeed_Turn(GameCore::Definition::GameSpeed_Turn &&);
    GameCore::Definition::GameSpeed_Turn & operator=(const GameCore::Definition::GameSpeed_Turn &);
    GameCore::Definition::GameSpeed_Turn & operator=(GameCore::Definition::GameSpeed_Turn &&);
    // XP2 declaration 0x2293ea0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235670
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cf0f0
    void SetCollectionIndex(uint32 index);
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9fd0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2965230
    int32 GetMonthIncrement() const;
    // XP2 declaration 0x2235680
    void SetMonthIncrement(int32 monthIncrement);
    // XP2 declaration 0x26679a0
    int32 GetTurnsPerIncrement() const;
    // XP2 declaration 0x2235690
    void SetTurnsPerIncrement(int32 turnsPerIncrement);
    const GameCore::Definition::GameSpeed * GetGameSpeedReference() const;
    // XP2 declaration 0x22945b0
    void SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference);
    // XP2 declaration 0x231c190
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
