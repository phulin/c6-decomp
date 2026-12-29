#include "GameCore/Cache/Player/List.hpp"
#include "GameCore/Cache/Player/IDList.hpp"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/ManagerLocalPlayer.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerInitializationEntry.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerManagerEntry.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.inl"
#include "au/GameCore/Cache/Player/Manager.cpp.h"

namespace GameCore::Cache::Player {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x27e3910
void Manager::ClearLists() {
    m_aAlivePlayers.clear();
    m_aAlivePlayerIDs.clear();
    m_aWasEverAlivePlayers.clear();
    m_aWasEverAlivePlayerIDs.clear();
    m_aAliveMajorCivs.clear();
    m_aAliveMajorCivIDs.clear();
    m_aWasEverAliveMajorCivs.clear();
    m_aWasEverAliveMajorCivIDs.clear();
    m_aAliveMinorCivs.clear();
    m_aAliveMinorCivIDs.clear();
    m_aAliveBarbarianCivs.clear();
    m_aAliveBarbarianCivIDs.clear();
}

// Linux XP2 RVA 0x27e36e0
Manager::Manager() {
    ms_pkInstance = this;
    m_eLocalPlayer = PlayerTypes::NO_PLAYER;
    m_eLocalObserver = PlayerTypes::NO_PLAYER;
    m_bIsInitialized = false;
    ClearLists();
}

// Linux XP2 RVA 0x27e42e0
Manager& Manager::GetInstance() {
    return *ms_pkInstance;
}









// Linux XP2 RVA 0x27e3ce0
void Manager::Uninitialize() {
    for (const auto& player : m_aAllocatedPlayers) {
        if (!player) continue;
        const auto id = player->GetID();
        player->Uninitialize();
        DeallocateInstance(id, player.get());
    }
    m_aAllocatedPlayers.clear();
    m_bIsInitialized = false;
}



} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e3cd0
void Manager::InitializeLists() {
    UpdateLists();
}

// Linux XP2 RVA 0x27e41e0
bool Manager::IsAlive(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsAlive();
    return false;
}

// Linux XP2 RVA 0x27e4220
bool Manager::IsBarbarian(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsBarbarian();
    return false;
}

// Linux XP2 RVA 0x27e4260
bool Manager::IsMajor(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsMajor();
    return false;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e4120
void Manager::Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (kEventData.m_bState) {
        auto& player = instance.GetPlayer(kEventData.m_ePlayer);
        auto* validPlayer = EditValidPlayer(kEventData.m_ePlayer);
        (!validPlayer ? AllocateInstance(kEventData.m_ePlayer) : validPlayer)->Initialize(&player, bUpdateChildObjects);
        GameCore::Cache::Map::Player::Visibility::Manager::GetInstance().InitializePlayer(kEventData.m_ePlayer, true);
    } else {
        if (IsValid(kEventData.m_ePlayer)) {
            GameCore::Cache::Map::Player::Visibility::Manager::GetInstance().UninitializePlayer(kEventData.m_ePlayer);
            auto* validPlayer2 = EditValidPlayer(kEventData.m_ePlayer);
            if (validPlayer2) {
                validPlayer2->Uninitialize();
                DeallocateInstance(kEventData.m_ePlayer, validPlayer2);
            }
        }
    }
    UpdateLists();
}

// Linux XP2 RVA 0x27e4100
void Manager::Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects) {
    m_eLocalPlayer = kEventData.m_eLocalPlayer;
    m_eLocalObserver = kEventData.m_eLocalObserver;
    UpdateLists();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e3e30
void Manager::Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck) {
    m_eLocalPlayer = pkManager->GetLocalPlayer();
    m_eLocalObserver = pkManager->GetLocalObserver();
    for (auto& wasEverAliveID : pkManager->GetWasEverAliveIDs()) {
        auto& player = EditPlayer(wasEverAliveID);
        player.Update(&pkManager->GetPlayer(wasEverAliveID), bUpdateChildObjects, bSyncCheck);
    }
    UpdateLists();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e39b0
void Manager::Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects) {
    m_bIsInitialized = true;
    m_eLocalPlayer = pkManager->GetLocalPlayer();
    m_eLocalObserver = pkManager->GetLocalObserver();
    m_aIDToIndex.clear();
    m_aIDToIndex.resize(65, -1);
    m_aIDToID.clear();
    m_aIDToID.resize(65, static_cast<GameCore::PlayerTypes>(-1));
    m_aIDToPlayer.clear();
    m_aIDToPlayer.resize(65, nullptr);
    m_aIndexToPlayer.clear();
    m_aIndexToPlayer.resize(65, nullptr);
    for (auto id : pkManager->GetWasEverAliveIDs())
        AllocateInstance(id)->Initialize(&pkManager->GetPlayer(id), bInitializeChildObjects);
    InitializeLists();
}

} // namespace GameCore::Cache::Player
