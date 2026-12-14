#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::string m_GameSpeedType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const GameSpeed* m_GameSpeedReference{};

    // Linux XP2 RVA 0x2293ea0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2235670
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cf0f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2235680
    void SetMonthIncrement(std::int32_t monthIncrement) { m_MonthIncrement = monthIncrement; }
    // Linux XP2 RVA 0x2235690
    void SetTurnsPerIncrement(std::int32_t turnsPerIncrement) { m_TurnsPerIncrement = turnsPerIncrement; }
    // Linux XP2 RVA 0x22945b0
    void SetGameSpeedReference(const GameSpeed* gameSpeedReference) { m_GameSpeedReference = gameSpeedReference; }

    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GetMonthIncrement() const { return m_MonthIncrement; }
    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2235630
    static void Construct();
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    void Destruct();
    // XP2 declaration 0x231c190
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
