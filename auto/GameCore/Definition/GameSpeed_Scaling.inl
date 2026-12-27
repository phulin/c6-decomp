#pragma once
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GameSpeed_Scaling::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GameSpeed_Scaling::SetDefaultCostMultiplier(int32 defaultCostMultiplier) {
    this->m_DefaultCostMultiplier = defaultCostMultiplier;
}
inline int32 GameCore::Definition::GameSpeed_Scaling::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GameSpeed_Scaling::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GameSpeed_Scaling::GetTypeHash() const {
    return m_GameSpeedScalingTypeHash;
}
inline uint32 GameCore::Definition::GameSpeed_Scaling::GetScalingTypeHash() const {
    return m_ScalingTypeHash;
}
inline int32 GameCore::Definition::GameSpeed_Scaling::GetDefaultCostMultiplier() const {
    return m_DefaultCostMultiplier;
}
namespace GameCore::Definition {
inline void GameSpeed_Scaling::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GameSpeed_Scaling::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GameSpeed_Scaling::~GameSpeed_Scaling() = default;
}
namespace GameCore::Definition {
inline const GameSpeed_DurationReferenceCollection & GameSpeed_Scaling::GetGameSpeedDurationCollection() const {
    return m_GameSpeedDurationCollection;
}
}
namespace GameCore::Definition {
inline void GameSpeed_Scaling::SetGameSpeedDurationCollection(GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    m_GameSpeedDurationCollection = std::move(gameSpeedDurationCollection);
}
}
