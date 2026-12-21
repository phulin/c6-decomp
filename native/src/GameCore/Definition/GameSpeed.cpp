#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/GameSpeed.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e3cd0
const char * GameSpeed::GetGameSpeedType() const {
    return m_GameSpeedType.c_str();
}

// Linux XP2 RVA 0x231c0e0
void GameSpeed::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c110
const char * GameSpeed::GetTypeName() const {
    return m_GameSpeedType.c_str();
}

// Linux XP2 RVA 0x22350a0
GameSpeed::GameSpeed() = default;

// Linux XP2 RVA 0x227c100
// Linux XP2 RVA 0x227c150
GameSpeed::~GameSpeed() = default;

// Linux XP2 RVA 0x2293a80
int32 GameSpeed::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2235130
void GameSpeed::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x295bd60
uint32 GameSpeed::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x22cddc0
void GameSpeed::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x21e4d50
uint32 GameSpeed::GetTypeHash() const {
    return m_GameSpeedTypeHash;
}

// Linux XP2 RVA 0x2a812f0
int32 GameSpeed::GetCivicUnlockMaxCost() const {
    return m_CivicUnlockMaxCost;
}

// Linux XP2 RVA 0x2235140
void GameSpeed::SetCivicUnlockMaxCost(int32 civicUnlockMaxCost) {
    m_CivicUnlockMaxCost = civicUnlockMaxCost;
}

// Linux XP2 RVA 0x2a81300
int32 GameSpeed::GetCivicUnlockMinCost() const {
    return m_CivicUnlockMinCost;
}

// Linux XP2 RVA 0x2235150
void GameSpeed::SetCivicUnlockMinCost(int32 civicUnlockMinCost) {
    m_CivicUnlockMinCost = civicUnlockMinCost;
}

// Linux XP2 RVA 0x2a81310
int32 GameSpeed::GetCivicUnlockPerTurnDrop() const {
    return m_CivicUnlockPerTurnDrop;
}

// Linux XP2 RVA 0x2235160
void GameSpeed::SetCivicUnlockPerTurnDrop(int32 civicUnlockPerTurnDrop) {
    m_CivicUnlockPerTurnDrop = civicUnlockPerTurnDrop;
}

// Linux XP2 RVA 0x2973f00
int32 GameSpeed::GetCostMultiplier() const {
    return m_CostMultiplier;
}

// Linux XP2 RVA 0x2235170
void GameSpeed::SetCostMultiplier(int32 costMultiplier) {
    m_CostMultiplier = costMultiplier;
}

// Linux XP2 RVA 0x21f9a50
void GameSpeed::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f9ab0
void GameSpeed::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) m_GameSpeedType = gameSpeedType;
    else m_GameSpeedType.Empty();
    m_GameSpeedTypeHash = gameSpeedType ? GameCore::Utilities::MakeHash(gameSpeedType) : 0;
}

// Linux XP2 RVA 0x295bd70
const char * GameSpeed::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21f9af0
void GameSpeed::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}

// Linux XP2 RVA 0x2be5990
const GameSpeed_ScalingReferenceCollection & GameSpeed::GetGameSpeedScalingCollection() const {
    return m_GameSpeedScalingCollection;
}

// Linux XP2 RVA 0x2293d60
void GameSpeed::SetGameSpeedScalingCollection(GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    m_GameSpeedScalingCollection = std::move(gameSpeedScalingCollection);
}

// Linux XP2 RVA 0x2667970
const GameSpeed_TurnReferenceCollection & GameSpeed::GetGameSpeedTurnCollection() const {
    return m_GameSpeedTurnCollection;
}

// Linux XP2 RVA 0x22940e0
void GameSpeed::SetGameSpeedTurnCollection(GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    m_GameSpeedTurnCollection = std::move(gameSpeedTurnCollection);
}

} // namespace GameCore::Definition
