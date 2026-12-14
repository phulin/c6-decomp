#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GetMonthIncrement() const { return m_MonthIncrement; }
    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

public:
    // XP2 declaration 0x21f9fd0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2235630
    static void Construct();
    // XP2 declaration 0x2235670
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235680
    void SetMonthIncrement(int32_t monthIncrement);
    // XP2 declaration 0x2235690
    void SetTurnsPerIncrement(int32_t turnsPerIncrement);
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    void Destruct();
    // XP2 declaration 0x2293ea0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22945b0
    void SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference);
    // XP2 declaration 0x22cf0f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c190
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
