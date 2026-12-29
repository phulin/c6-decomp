#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int32 monthIncrement) {
    this->m_MonthIncrement = monthIncrement;
}
inline void GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int32 turnsPerIncrement) {
    this->m_TurnsPerIncrement = turnsPerIncrement;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GameSpeed_Turn::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetTurnsPerIncrement() const {
    return m_TurnsPerIncrement;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetMonthIncrement() const {
    return m_MonthIncrement;
}
namespace GameCore::Definition {
inline void GameSpeed_Turn::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GameSpeed_Turn::SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference) { m_GameSpeedReference = gameSpeedReference; }
}
namespace GameCore::Definition {
inline void GameSpeed_Turn::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
