#include "String/BasicT.inl"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GameSpeed.hpp"

// Linux XP2 RVA 0x2235670
void GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235680
void GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int32 monthIncrement) {
    this->m_MonthIncrement = monthIncrement;
}

// Linux XP2 RVA 0x2235690
void GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int32 turnsPerIncrement) {
    this->m_TurnsPerIncrement = turnsPerIncrement;
}

// Linux XP2 RVA 0x2293ea0
int32 GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cf0f0
void GameCore::Definition::GameSpeed_Turn::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x26679a0
int32 GameCore::Definition::GameSpeed_Turn::GetTurnsPerIncrement() const {
    return m_TurnsPerIncrement;
}

// Linux XP2 RVA 0x2965230
int32 GameCore::Definition::GameSpeed_Turn::GetMonthIncrement() const {
    return m_MonthIncrement;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9fd0
void GameSpeed_Turn::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}

// Linux XP2 RVA 0x22945b0
void GameSpeed_Turn::SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference) { m_GameSpeedReference = gameSpeedReference; }

// Linux XP2 RVA 0x231c190
void GameSpeed_Turn::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2235630
GameSpeed_Turn::GameSpeed_Turn() = default;

// Linux XP2 RVA 0x227c2c0
// Linux XP2 RVA 0x227c2f0
GameSpeed_Turn::~GameSpeed_Turn() = default;

} // namespace GameCore::Definition
