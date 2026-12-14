#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_Turn : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9fd0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2235630
    GameSpeed_Turn();
    // XP2 declaration 0x2235670
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235680
    void SetMonthIncrement(int32_t monthIncrement);
    // XP2 declaration 0x2235690
    void SetTurnsPerIncrement(int32_t turnsPerIncrement);
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    virtual ~GameSpeed_Turn();
    // XP2 declaration 0x2293ea0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22945b0
    void SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference);
    // XP2 declaration 0x22cf0f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c190
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_MonthIncrement;  // 0x18
    int32_t m_TurnsPerIncrement;  // 0x1c
    String::Basic m_GameSpeedType;  // 0x20
    const GameCore::Definition::GameSpeed * m_GameSpeedReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
