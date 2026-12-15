#include "GameCore/Definition/GameSpeed_Turn.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9fd0
void GameSpeed_Turn::SetGameSpeedType(const char* gameSpeedType) {
    m_GameSpeedType = gameSpeedType ? gameSpeedType : "";
}

// Linux XP2 RVA 0x2235630
GameSpeed_Turn::GameSpeed_Turn() = default;

// Linux XP2 RVA 0x227c2c0
// Linux XP2 RVA 0x227c2f0
GameSpeed_Turn::~GameSpeed_Turn() = default;

// Linux XP2 RVA 0x231c190
void GameSpeed_Turn::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2293ea0
    [[nodiscard]] std::int32_t GameSpeed_Turn::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2235670
    void GameSpeed_Turn::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cf0f0
    void GameSpeed_Turn::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2235680
    void GameSpeed_Turn::SetMonthIncrement(std::int32_t monthIncrement) { m_MonthIncrement = monthIncrement; }

    // Linux XP2 RVA 0x2235690
    void GameSpeed_Turn::SetTurnsPerIncrement(std::int32_t turnsPerIncrement) { m_TurnsPerIncrement = turnsPerIncrement; }

    // Linux XP2 RVA 0x22945b0
    void GameSpeed_Turn::SetGameSpeedReference(const GameSpeed* gameSpeedReference) { m_GameSpeedReference = gameSpeedReference; }

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GameSpeed_Turn::GetMonthIncrement() const { return m_MonthIncrement; }

    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GameSpeed_Turn::GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

}
