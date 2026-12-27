#pragma once
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard) {
    this->m_NumberOfTurnsOnStandard = numberOfTurnsOnStandard;
}
inline void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int32 numberOfTurnsScaled) {
    this->m_NumberOfTurnsScaled = numberOfTurnsScaled;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GameSpeed_Duration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsOnStandard() const {
    return m_NumberOfTurnsOnStandard;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsScaled() const {
    return m_NumberOfTurnsScaled;
}
namespace GameCore::Definition {
inline void GameSpeed_Duration::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
    } else {
        m_GameSpeedScalingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GameSpeed_Duration::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GameSpeed_Duration::~GameSpeed_Duration() = default;
}
