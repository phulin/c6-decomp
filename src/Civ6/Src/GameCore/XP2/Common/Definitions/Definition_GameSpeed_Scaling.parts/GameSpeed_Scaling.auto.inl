#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
        m_GameSpeedScalingTypeHash = GameCore::Utilities::MakeHash(gameSpeedScalingType);
    } else {
        m_GameSpeedScalingType.Empty();
        m_GameSpeedScalingTypeHash = 0;
    }
}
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
inline void GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    if (scalingType) {
        m_ScalingType = scalingType;
        m_ScalingTypeHash = GameCore::Utilities::MakeHash(scalingType);
    } else {
        m_ScalingType.Empty();
        m_ScalingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GameSpeed_Scaling::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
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
