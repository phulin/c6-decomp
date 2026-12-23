#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fcf740
void CityManager::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_eState = InitializationState::INITIALIZING;
    m_cityAis.Clear();
    m_pkPlayer = pkPlayer;

    m_turnActivatedSignal = m_pkPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &CityManager::DoTurnActivate));
    m_turnSignal = m_pkPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot(this, &CityManager::DoTurn));
    m_turnDeactivatedSignal = m_pkPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &CityManager::DoTurnDeactivate));
    m_startTurnSignal = m_pkPlayer->GetSignals().OnStartNewTurn.Subscribe(
        Message::Slot(this, &CityManager::StartTurn));
    m_offTurnSignal = m_pkPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &CityManager::DoOffTurn));

    m_cityYieldsCalculated = false;
    m_eState = InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x1fcfe00
void CityManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    for (auto& build : m_cityAis) build.AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x1fcff70
GameCore::AI::CityBuild * CityManager::Find(GameCore::IDType id) {
    return m_cityAis.Find(id);
}

// Linux XP2 RVA 0x1fcf9f0
void CityManager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation) {
        for (auto& cityAi : m_cityAis) cityAi.DoTurnActivate(priority, firstActivation);
    }
}

// Linux XP2 RVA 0x1fcfa90
bool CityManager::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) cityAi.DoTurn(priority);
    return true;
}

// Linux XP2 RVA 0x1fd0700
bool CityManager::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}

} // namespace GameCore::AI
