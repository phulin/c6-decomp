#include "GameCore/Player/Manager.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "String/BasicT.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_eLocalObserver == ePlayer || static_cast<int>(m_eLocalObserver) == 1000;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2667930
GameCore::PlayerTypes Manager::GetLocalObserver() const {
    return m_eLocalObserver;
}

// Linux XP2 RVA 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    m_eLocalObserver = ePlayer;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b51830
bool GameCore::Player::Manager::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x206d900
const GameCore::Player::List & GameCore::Player::Manager::GetAlive() const { return m_aAlivePlayers; }

// Linux XP2 RVA 0x1fe5640
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveIDs() const { return m_aAlivePlayerIDs; }

// Linux XP2 RVA 0x24273f0
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAlive() const { return m_aWasEverAlivePlayers; }

// Linux XP2 RVA 0x26a8ed0
const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveIDs() const { return m_aWasEverAlivePlayerIDs; }

// Linux XP2 RVA 0x206deb0
const GameCore::Player::List & GameCore::Player::Manager::GetAliveMajors() const { return m_aAliveMajorCivs; }

// Linux XP2 RVA 0x2004210
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveMajorIDs() const { return m_aAliveMajorCivIDs; }

// Linux XP2 RVA 0x263d5d0
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs; }

// Linux XP2 RVA 0x2423740
const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveMajorIDs() const { return m_aWasEverAliveMajorCivIDs; }

// Linux XP2 RVA 0x20a0d40
const GameCore::Player::List & GameCore::Player::Manager::GetAliveMinors() const { return m_aAliveMinorCivs; }

// Linux XP2 RVA 0x208ea10
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveMinorIDs() const { return m_aAliveMinorCivIDs; }

// Linux XP2 RVA 0x242d200
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMinors() const { return m_aWasEverAliveMinorCivs; }

// Linux XP2 RVA 0x20b9e20
const GameCore::Player::List & GameCore::Player::Manager::GetAliveFreeCities() const { return m_aAliveFreeCityCivs; }

// Linux XP2 RVA 0x28205f0
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveFreeCityIDs() const { return m_aAliveFreeCityCivIDs; }

// Linux XP2 RVA 0x20b9e30
const GameCore::Player::List & GameCore::Player::Manager::GetAliveBarbarians() const { return m_aAliveBarbarianCivs; }

// Linux XP2 RVA 0x20dfd50
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveBarbarianIDs() const { return m_aAliveBarbarianCivIDs; }

// Linux XP2 RVA 0x24274a0
const GameCore::Player::TeamMap & GameCore::Player::Manager::GetTeamPlayersMap() const { return m_aTeamPlayersMap; }

// Linux XP2 RVA 0x2667920
GameCore::PlayerTypes GameCore::Player::Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

// Linux XP2 RVA 0x2b53250
void GameCore::Player::Manager::CreateComponents() {}

namespace GameCore::Player {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x2b51640
Manager::~Manager() {
    if (ms_pkInstance == this) ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x1fcc1b0
Instance & Manager::GetPlayer(PlayerTypes ePlayer) {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x256d6a0
const Instance & Manager::GetPlayer(PlayerTypes ePlayer) const {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2423430
Instance & Manager::EditPlayer(PlayerTypes ePlayer) {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2003940
const Instance * Manager::GetValidPlayer(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}

// Linux XP2 RVA 0x2427d30
Instance * Manager::EditValidPlayer(PlayerTypes ePlayer) {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}

// Linux XP2 RVA 0x2004680
const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}

// Linux XP2 RVA 0x27aa4e0
const PlayerTypes * Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}

// Linux XP2 RVA 0x2005000
bool Manager::IsValidRange(PlayerTypes ePlayer) const {
    return static_cast<uint>(ePlayer) < static_cast<uint>(PlayerTypes::MAX_PLAYER_ID);
}

// Linux XP2 RVA 0x2004fc0
bool Manager::IsValid(PlayerTypes ePlayer) const {
    return IsValidRange(ePlayer) && m_aIDToIndex[static_cast<int>(ePlayer)] != -1;
}

// Linux XP2 RVA 0x2b51f30
List & Manager::EditTeamPlayers(TeamTypes eTeam) {
    return m_aTeamPlayersMap[eTeam];
}

// Linux XP2 RVA 0x2b52940
const List * Manager::GetTeamPlayers(TeamTypes eTeam) const {
    const auto it = m_aTeamPlayersMap.find(eTeam);
    if (it != m_aTeamPlayersMap.end()) return &it->second;
    return nullptr;
}

// Linux XP2 RVA 0x2b529b0
TeamTypes Manager::GetListTeamID(const List * teamMembers) const {
    return teamMembers && !teamMembers->empty() ? teamMembers->front()->GetTeam() : TeamTypes(-1);
}

// Linux XP2 RVA 0x2b52c60
bool Manager::SetLocalPlayerToObserver() {
    if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsAI(m_eLocalPlayer);
    return true;
}

// Linux XP2 RVA 0x2b52c80
bool Manager::SetLocalPlayerTo(PlayerTypes ePlayer) {
    SetLocalPlayerAndObserver(ePlayer, m_eLocalObserver, false);
    return true;
}

// Linux XP2 RVA 0x2b52d60
void Manager::InitializeLocalPlayer(PlayerTypes ePlayer) {
    m_eLocalPlayer = ePlayer;
    m_eLocalObserver = ePlayer == PlayerTypes::NO_PLAYER ? PlayerTypes::OBSERVER_ID : ePlayer;
}

// Linux XP2 RVA 0x2b52d90
PlayerTypes Manager::GetFirstTurnActiveHuman() const {
    for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (player->IsHuman() && player->IsTurnActive()) return player->GetID();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2b52fe0
Manager::PropertyMap & Manager::EditDefaultProperties() {
    return m_kDefaultProperties;
}

// Linux XP2 RVA 0x2b53260
Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53270
const Manager & Manager::Get() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53280
Manager & Manager::EditInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53290
Manager & Manager::Edit() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b532a0
bool Manager::HasInstance() {
    return ms_pkInstance != nullptr;
}

// Linux XP2 RVA 0x2b532b0
void Manager::SetInstance(Manager * pkInstance) {
    if (ms_pkInstance == pkInstance) return;
    delete ms_pkInstance;
    ms_pkInstance = pkInstance;
}

// Linux XP2 RVA 0x2b52740
bool Manager::IsAlive(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsAlive();
}

// Linux XP2 RVA 0x2b52780
bool Manager::WasEverAlive(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).WasEverAlive();
}

// Linux XP2 RVA 0x2b527c0
bool Manager::IsBarbarian(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsBarbarian();
}

// Linux XP2 RVA 0x2b52800
bool Manager::IsFreeCities(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsFreeCities();
}

// Linux XP2 RVA 0x2b52840
bool Manager::IsMajor(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsMajor();
}

// Linux XP2 RVA 0x2b52880
bool Manager::IsMinor(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsMinor();
}

// Linux XP2 RVA 0x2b528c0
bool Manager::IsHuman(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsHuman();
}

// Linux XP2 RVA 0x2b52900
bool Manager::IsAI(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsAI();
}

// Linux XP2 RVA 0x206e200
int Manager::GetAliveMajorsCount() const {
    return static_cast<int>(m_aAliveMajorCivs.size());
}

// Linux XP2 RVA 0x20b9e00
int Manager::GetWasEverAliveCount() const {
    return static_cast<int>(m_aWasEverAlivePlayerIDs.size());
}

// Linux XP2 RVA 0x20e0680
int Manager::GetAliveMinorsCount() const {
    return static_cast<int>(m_aAliveMinorCivs.size());
}

// Linux XP2 RVA 0x2118ef0
int Manager::GetWasEverAliveMajorsCount() const {
    return static_cast<int>(m_aWasEverAliveMajorCivs.size());
}

// Linux XP2 RVA 0x2425460
int Manager::GetWasEverAliveMinorsCount() const {
    return static_cast<int>(m_aWasEverAliveMinorCivs.size());
}

// Linux XP2 RVA 0x2cdbbf0
int Manager::GetAliveBarbariansCount() const {
    return static_cast<int>(m_aAliveBarbarianCivs.size());
}

} // namespace GameCore::Player
