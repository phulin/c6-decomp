#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/AI/CityManager.cpp.h"

#include <algorithm>

namespace GameCore::AI {

static const int CurrentVersion_GameCore_AI_CityManager = 2;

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

// Linux XP2 RVA 0x1fcf530
void CityManager::Write(::Serialization::OStream & stream) const {
    stream << CurrentVersion_GameCore_AI_CityManager;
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

} // namespace GameCore::AI

namespace GameCore::AI {
CityManager::~CityManager() = default;
}
