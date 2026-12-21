#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"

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

// Linux XP2 RVA 0x27d3390
bool Manager::IsInitialized() const {
    return m_bIsInitialized;
}

// Linux XP2 RVA 0x2715d10
bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && m_aIDToIndex[unsigned(ePlayer)] != -1;
}

// Linux XP2 RVA 0x271c950
const GameCore::Cache::Player::Instance & Manager::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2715c90
const GameCore::Cache::Player::Instance * Manager::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}

// Linux XP2 RVA 0x27f5e50
const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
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
