#include "GameCore/Player/Manager.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    const auto observer = GetLocalObserver();
    return observer == ePlayer || static_cast<int>(observer) == 1000;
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
