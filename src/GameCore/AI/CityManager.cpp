#include "FAutoVariableAccess.inl"
#include "RecycledIDContainer.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/RecycledIDStreams.inl"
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
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/AI/CityManager.cpp.h"

#include <algorithm>

namespace GameCore::AI {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x1fcf640
CityManager::CityManager(GameCore::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_eState(InitializationState::UNINITIALIZED) {}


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

// Linux XP2 RVA 0x1fcfe90
void CityManager::Uninitialize() {
    m_eState = InitializationState::UNINITIALIZING;
    m_pkPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
    m_pkPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
    m_pkPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    m_pkPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
    m_pkPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
    m_eState = InitializationState::UNINITIALIZED;
}

// Linux XP2 RVA 0x1fcff70
GameCore::AI::CityBuild * CityManager::Find(GameCore::IDType id) {
    return m_cityAis.Find(id);
}

// Linux XP2 RVA 0x1fcff80
void CityManager::Destroy(GameCore::AI::CityBuild * ai) {
    if (ai) {
        GameCore::IDType id = ai->m_cityAiID.get();
        m_cityAis.Remove(id);
    }
}

// Linux XP2 RVA 0x1fcff20
GameCore::AI::CityBuild * CityManager::Create() {
    GameCore::AI::CityBuild * cityAi = nullptr;
    if (IsInitialized()) {
        GameCore::IDType cityId = m_cityAis.Add(&cityAi);
        cityAi->m_cityAiID = cityId;
    }
    return cityAi;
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

// Linux XP2 RVA 0x1fcfb20
void CityManager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) cityAi.DoTurnDeactivate(priority);
}

// Linux XP2 RVA 0x1fcffa0
bool CityManager::IsDoneOffTurn() const {
    bool doneOffTurn = true;
    for (const auto& cityAi : m_cityAis)
        doneOffTurn &= cityAi.HasAnalyzedSurroundings();
    return doneOffTurn;
}

// Linux XP2 RVA 0x1fcf530
void CityManager::Write(::Serialization::OStream & stream) const {
    stream << CurrentVersion;
    GameCore::PlayerTypes playerId = m_pkPlayer->GetID();
    stream << playerId;
    stream << m_cityAis;
}

// Linux XP2 RVA 0x1fcf5a0
void CityManager::Read(::Serialization::IStream & stream) {
    int iVersion;
    stream >> iVersion;
    GameCore::PlayerTypes playerId;
    const GameCore::PlayerTypes defaultPlayer = static_cast<GameCore::PlayerTypes>(-1);
    Serialization::ReadVersioned(stream, playerId, iVersion, 2,
        m_pkPlayer ? m_pkPlayer->GetID() : defaultPlayer);
    GameCore::Player::Instance * player;
    if (playerId != static_cast<GameCore::PlayerTypes>(-1)) {
        player = &GameCore::Player::Manager::GetInstance().GetPlayer(playerId);
        m_pkPlayer = player;
    } else {
        player = m_pkPlayer;
    }
    if (!player) {
        stream >> m_cityAis;
        return;
    }
    Initialize(player);
    stream >> m_cityAis;
}

// Linux XP2 RVA 0x1fd0030
FAutoArchive * CityManager::CreateCityBuildAi(
    FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const GameCore::Player::ComponentID cityAiID(archiveHeader.GetID());
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(cityAiID.GetPlayer());
    GameCore::AI::CityManager & cityAiManager = player.GetCityManager();
    GameCore::AI::CityBuild * cityBuild = cityAiManager.m_cityAis.AddAt(cityAiID.GetID());
    if (cityBuild) {
        cityBuild->GetAutoArchive().load(archiveData);
        cityBuild->PostAutoArchiveCreate();
        return &cityBuild->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x1fd00c0
bool CityManager::DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive) {
    const GameCore::Player::ComponentID cityAiID(destroyArchive.GetID());
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(cityAiID.GetPlayer());
    GameCore::AI::CityManager & cityAiManager = player.GetCityManager();
    if (!cityAiManager.m_cityAis.Find(cityAiID.GetID())) return false;
    cityAiManager.m_cityAis.Remove(cityAiID.GetID());
    return true;
}

// Linux XP2 RVA 0x1fcfbb0
bool CityManager::StartTurn(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) {
        cityAi.m_doneOffTurn = false;
        cityAi.m_threadedEvaluator.ResetTurn();
    }
    m_cityYieldsCalculated = false;
    return true;
}

// Linux XP2 RVA 0x1fcfc60
GameCore::AI::OffTurnProcessingStatus CityManager::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    GameCore::AI::OffTurnProcessingStatus status =
        GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
    bool doneOffTurn = true;
    for (const auto& cityAi : m_cityAis)
        doneOffTurn &= cityAi.HasAnalyzedSurroundings();
    if (doneOffTurn) return status;
    if (!m_cityYieldsCalculated) {
        for (auto& cityAi : m_cityAis) cityAi.CalculateYields();
        m_cityYieldsCalculated = true;
    }
    for (auto& cityAi : m_cityAis) {
        status = std::max(cityAi.DoOffTurn(shouldContinue), status);
    }
    return status;
}

// Linux XP2 RVA 0x1fd0700
bool CityManager::IsInitialized() const {
    return m_eState == InitializationState::INITIALIZED;
}

} // namespace GameCore::AI

namespace GameCore::AI {
CityManager::~CityManager() = default;
}
