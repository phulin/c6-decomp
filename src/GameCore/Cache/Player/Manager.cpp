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

// Linux XP2 RVA 0x278a430
const GameCore::Cache::Player::List & Manager::GetAlive() const {
    return m_aAlivePlayers;
}

// Linux XP2 RVA 0x27a64f0
const GameCore::Cache::Player::IDList & Manager::GetAliveBarbarianIDs() const {
    return m_aAliveBarbarianCivIDs;
}

// Linux XP2 RVA 0x27a65a0
int Manager::GetAliveBarbariansCount() const {
    return m_aAliveBarbarianCivs.size();
}

// Linux XP2 RVA 0x2717a60
const GameCore::Cache::Player::IDList & Manager::GetAliveIDs() const {
    return m_aAlivePlayerIDs;
}

// Linux XP2 RVA 0x27a6490
const GameCore::Cache::Player::IDList & Manager::GetAliveMajorIDs() const {
    return m_aAliveMajorCivIDs;
}

// Linux XP2 RVA 0x27a6570
int Manager::GetAliveMajorsCount() const {
    return m_aAliveMajorCivs.size();
}

// Linux XP2 RVA 0x27a64d0
const GameCore::Cache::Player::IDList & Manager::GetAliveMinorIDs() const {
    return m_aAliveMinorCivIDs;
}

// Linux XP2 RVA 0x27a6590
int Manager::GetAliveMinorsCount() const {
    return m_aAliveMinorCivs.size();
}

// Linux XP2 RVA 0x27a6560
int Manager::GetWasEverAliveCount() const {
    return m_aWasEverAlivePlayerIDs.size();
}

// Linux XP2 RVA 0x27a3090
const GameCore::Cache::Player::IDList & Manager::GetWasEverAliveIDs() const {
    return m_aWasEverAlivePlayerIDs;
}

// Linux XP2 RVA 0x27a64b0
const GameCore::Cache::Player::IDList & Manager::GetWasEverAliveMajorIDs() const {
    return m_aWasEverAliveMajorCivIDs;
}

// Linux XP2 RVA 0x27a6580
int Manager::GetWasEverAliveMajorsCount() const {
    return m_aWasEverAliveMajorCivs.size();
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
