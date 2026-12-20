#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2ba0b40
void GameCore::Player::TurnManager::Uninitialize() {
}

// Linux XP2 RVA 0x2ba0b50
void GameCore::Player::TurnManager::Reset() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b20
TurnManager::~TurnManager() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b10
TurnManager::TurnManager(GameCore::Player::Instance * pPlayer)
    : m_pPlayer(pPlayer) {}

// Linux XP2 RVA 0x2ba0b30
void TurnManager::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
}

// Linux XP2 RVA 0x2ba1750
void TurnManager::DoBeginTurn() {
    m_pPlayer->GetAiControlManager().BeginTurn();
}

// Linux XP2 RVA 0x2ba17b0
void TurnManager::DoSetTurnComplete(GameCore::Events::TurnRequest::RequestSubTypes eRequestType) {
    m_pPlayer->EditCities().DoSetTurnComplete(eRequestType);
}

} // namespace GameCore::Player
