#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};
    std::string m_GameSpeedType{};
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

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GetMonthIncrement() const { return m_MonthIncrement; }
    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

    void SetGameSpeedType(const char * gameSpeedType);
    GameSpeed_Turn();
    ~GameSpeed_Turn() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
