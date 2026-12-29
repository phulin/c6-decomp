#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
namespace GameCore::Definition {
inline const char * GameSpeed::GetGameSpeedType() const {
    return m_GameSpeedType.c_str();
}
}
namespace GameCore::Definition {
inline void GameSpeed::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GameSpeed::GetTypeName() const {
    return m_GameSpeedType.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 GameSpeed::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 GameSpeed::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 GameSpeed::GetTypeHash() const {
    return m_GameSpeedTypeHash;
}
}
namespace GameCore::Definition {
inline int32 GameSpeed::GetCivicUnlockMaxCost() const {
    return m_CivicUnlockMaxCost;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetCivicUnlockMaxCost(int32 civicUnlockMaxCost) {
    m_CivicUnlockMaxCost = civicUnlockMaxCost;
}
}
namespace GameCore::Definition {
inline int32 GameSpeed::GetCivicUnlockMinCost() const {
    return m_CivicUnlockMinCost;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetCivicUnlockMinCost(int32 civicUnlockMinCost) {
    m_CivicUnlockMinCost = civicUnlockMinCost;
}
}
namespace GameCore::Definition {
inline int32 GameSpeed::GetCivicUnlockPerTurnDrop() const {
    return m_CivicUnlockPerTurnDrop;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetCivicUnlockPerTurnDrop(int32 civicUnlockPerTurnDrop) {
    m_CivicUnlockPerTurnDrop = civicUnlockPerTurnDrop;
}
}
namespace GameCore::Definition {
inline int32 GameSpeed::GetCostMultiplier() const {
    return m_CostMultiplier;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetCostMultiplier(int32 costMultiplier) {
    m_CostMultiplier = costMultiplier;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
        m_GameSpeedTypeHash = GameCore::Utilities::MakeHash(gameSpeedType);
    } else {
        m_GameSpeedType.Empty();
        m_GameSpeedTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline const char * GameSpeed::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const GameSpeed_ScalingReferenceCollection & GameSpeed::GetGameSpeedScalingCollection() const {
    return m_GameSpeedScalingCollection;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetGameSpeedScalingCollection(GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    m_GameSpeedScalingCollection = std::move(gameSpeedScalingCollection);
}
}
namespace GameCore::Definition {
inline const GameSpeed_TurnReferenceCollection & GameSpeed::GetGameSpeedTurnCollection() const {
    return m_GameSpeedTurnCollection;
}
}
namespace GameCore::Definition {
inline void GameSpeed::SetGameSpeedTurnCollection(GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    m_GameSpeedTurnCollection = std::move(gameSpeedTurnCollection);
}
}
