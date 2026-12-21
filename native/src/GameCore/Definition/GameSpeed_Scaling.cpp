#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22354e0
void GameCore::Definition::GameSpeed_Scaling::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22354f0
void GameCore::Definition::GameSpeed_Scaling::SetDefaultCostMultiplier(int32 defaultCostMultiplier) {
    this->m_DefaultCostMultiplier = defaultCostMultiplier;
}

// Linux XP2 RVA 0x2293b20
int32 GameCore::Definition::GameSpeed_Scaling::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ce8e0
void GameCore::Definition::GameSpeed_Scaling::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22cee10
uint32 GameCore::Definition::GameSpeed_Scaling::GetTypeHash() const {
    return m_GameSpeedScalingTypeHash;
}

// Linux XP2 RVA 0x2be59c0
uint32 GameCore::Definition::GameSpeed_Scaling::GetScalingTypeHash() const {
    return m_ScalingTypeHash;
}

// Linux XP2 RVA 0x2be5a20
int32 GameCore::Definition::GameSpeed_Scaling::GetDefaultCostMultiplier() const {
    return m_DefaultCostMultiplier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
        m_GameSpeedScalingTypeHash = GameCore::Utilities::MakeHash(gameSpeedScalingType);
    } else {
        m_GameSpeedScalingType.Empty();
        m_GameSpeedScalingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9e60
void GameSpeed_Scaling::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}

// Linux XP2 RVA 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    if (scalingType) {
        m_ScalingType = scalingType;
        m_ScalingTypeHash = GameCore::Utilities::MakeHash(scalingType);
    } else {
        m_ScalingType.Empty();
        m_ScalingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c150
void GameSpeed_Scaling::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}

// Linux XP2 RVA 0x2235450
GameSpeed_Scaling::GameSpeed_Scaling() = default;

// Linux XP2 RVA 0x227c230
// Linux XP2 RVA 0x227c270
GameSpeed_Scaling::~GameSpeed_Scaling() = default;

// Linux XP2 RVA 0x2be59d0
const GameSpeed_DurationReferenceCollection & GameSpeed_Scaling::GetGameSpeedDurationCollection() const {
    return m_GameSpeedDurationCollection;
}

// Linux XP2 RVA 0x2294480
void GameSpeed_Scaling::SetGameSpeedDurationCollection(GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    m_GameSpeedDurationCollection = std::move(gameSpeedDurationCollection);
}

} // namespace GameCore::Definition
