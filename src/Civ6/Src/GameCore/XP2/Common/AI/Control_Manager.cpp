#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/AI/Control/Manager.cpp.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/Player/Signals.cpp.h"
#include "au/GameCore/AI/Control/UnitEvaluator.cpp.h"

// (conversion instantiation removed)
template void ::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>::Destroy(unsigned*, unsigned);

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201d2b0
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("AI::Control::Manager"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_hasOutOfTurnProcessing(AutoVariableString("m_hasOutOfTurnProcessing"), m_syncArchive, false, false),
      m_bInitialized(AutoVariableString("m_bInitialized"), m_syncArchive, false, false),
      m_bSyncTurns(AutoVariableString("m_bSyncTurns"), m_syncArchive, false, false),
      m_bRunningAsHuman(AutoVariableString("m_bRunningAsHuman"), m_syncArchive, false, false),
      m_currentPriority(AutoVariableString("m_currentPriority"), m_syncArchive,
                        ControlPriority::CP_INVALID_PRIORITY, false),
      m_destroying(AutoVariableString("m_destroying"), m_syncArchive, GameCore::INVALID_ID, false) {}

// Linux XP2 RVA 0x201d690
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x201d9a0
void Manager::Initialize(GameCore::Player::Instance * player) {
    m_controllers.Clear();
    const GameCore::Configuration::Game::Instance & kConfiguration =
        *GameCore::Context::Globals::GetConfiguration();
    m_bSyncTurns = kConfiguration.IsNetworkMultiplayer();
    m_player = player;
    m_bInitialized = true;
    m_hasOutOfTurnProcessing = false;
    m_bRunningAsHuman = false;
    m_currentPriority = ControlPriority::CP_INVALID_PRIORITY;
    m_destroying = GameCore::INVALID_ID;
    InitArchive();

    m_unitCreatedHandle = player->GetSignals().OnUnitCreated.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnUnitCreated));
    m_connectionSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnPlayerConnectionChange));
    m_disconnectionSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnPlayerConnectionChange));
}

// Linux XP2 RVA 0x201dde0
void Manager::InitializePostLoad() {
    if (!m_player) return;

    m_activationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetCityManager(), &GameCore::AI::CityManager::DoTurnActivate));
    if (m_player->IsBarbarian()) {
        m_activationFunctions.push_back(GameCore::Message::Slot(
            GameCore::Barbarian::Manager::Edit(), &GameCore::Barbarian::Manager::DoTurnActivate));
    } else if (m_player->IsFreeCities()) {
        m_activationFunctions.push_back(GameCore::Message::Slot(
            GameCore::FreeCities::Manager::Edit(), &GameCore::FreeCities::Manager::DoTurnActivate));
    }
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->EditUnitPlanning(), &GameCore::AI::Planning::Manager::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetDiplomaticAI(), &GameCore::AI::Diplomatic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetReligiousAI(), &GameCore::AI::Religious::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->EditTargets(), &GameCore::AI::Targets::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetGrandStrategicAI(), &GameCore::AI::GrandStrategic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        GameCore::AI::Governors::Edit(m_player), &GameCore::AI::Governors::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetResearchAI(), &GameCore::AI::Research::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetEconomicAI(), &GameCore::AI::Economic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetEspionageAI(), &GameCore::AI::Espionage::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetCultureAI(), &GameCore::AI::CultureAi::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetMilitaryAI(), &GameCore::AI::Military::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurnActivate));

    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->EditTargets(), &GameCore::AI::Targets::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetCityManager(), &GameCore::AI::CityManager::DoTurn));
    m_turnFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetReligiousAI(), &GameCore::AI::Religious::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurn));

    m_deactivationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurnEnd));
    m_deactivationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurnEnd));
    m_deactivationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurnEnd));

    for (GameCore::AI::Control::Contract *& contract : m_managedContracts) {
        if (contract) contract->InitializePostLoad();
    }
}

// Linux XP2 RVA 0x201dbd0
void Manager::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_CONTROL_MANAGER}.GetBits()
        : UINT32_MAX);
    m_activationFunctions.clear();
    m_turnFunctions.clear();
    m_deactivationFunctions.clear();
}

// Linux XP2 RVA 0x201f0e0
void Manager::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    if (contract) m_managedContracts.push_back(contract);
}

// Linux XP2 RVA 0x201e5e0
GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

// Linux XP2 RVA 0x201e620
const GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) const {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

// Linux XP2 RVA 0x201f2c0
void Manager::GetMyUnits(GameCore::IDType id, GameCore::IdList & unitList) const {
    unitList.clear();
    const GameCore::Player::Units & kPlayerUnits = m_player->GetUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == id && !it->IsDelayedDeath()) {
            unitList.push_back(it->GetID());
        }
    }
}

// Linux XP2 RVA 0x201f3a0
void Manager::GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const {
    cityList.clear();
    const GameCore::Player::Cities & kPlayerCities = m_player->GetCities();
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        if (it->GetAiController() == id) {
            cityList.push_back(it->GetID());
        }
    }
}

// Linux XP2 RVA 0x201f020
bool Manager::IsDoneTurn() const {
    return m_currentPriority == ControlPriority::CP_INVALID_PRIORITY;
}

// Linux XP2 RVA 0x201f930
void Manager::AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const {
    auto * city = GameCore::City::CManager::EditCity(
        GameCore::Player::ComponentID{m_player->GetID(), cityId, GameCore::Player::ComponentID::CITY});
    if (city) city->SetAiController(controlId);
}

// Linux XP2 RVA 0x201f250
bool Manager::CheckContract(GameCore::IDType id) const {
    for (Contract * contract : m_managedContracts) {
        if (contract && contract->GetId() == id) return true;
    }
    return false;
}

// Linux XP2 RVA 0x201f1e0
GameCore::AI::Control::Contract * Manager::FindContract(GameCore::IDType id) {
    GameCore::AI::Control::Contract * result = nullptr;
    auto it = m_managedContracts.begin();
    auto end = m_managedContracts.end();
    for (; it != end; ++it) {
        if (*it && (*it)->GetId() == id) {
            result = *it;
            break;
        }
    }
    return result;
}

// Linux XP2 RVA 0x201f040
void Manager::SubmitContract(GameCore::AI::Control::Handle & contract) {
    if (contract != nullptr &&
        contract->GetProgress() <= Contract::ContractProgress::CP_CLAIMED) {
        contract->SubmitContract();
        m_managedContracts.push_back(contract.get());
        if (m_player->GetSignals().OnReceivedNewContract.Dispatch(contract)) {
            contract->MarkContractAccepted();
        }
    }
}

// Linux XP2 RVA 0x201dc60
void Manager::OnUnitCreated(GameCore::Unit::Instance * unit) {
    if (m_player->IsTurnActive() && !m_player->IsHuman()) {
        for (auto controller = m_controllers.Begin(); controller != m_controllers.End(); ++controller) {
            if (controller->GetRecruitPriority() == ControlPriority::CP_DEFAULT_PRIORITY) {
                unit->SetProcessedTurn(true);
                unit->FinishMoves();
                break;
            }
        }

        if (m_currentPriority == ControlPriority::CP_INVALID_PRIORITY) {
            m_currentPriority = ControlPriority::CP_DEFAULT_PRIORITY;
        }
    }
}

// Linux XP2 RVA 0x201dd70
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    if (m_player->GetID() == player && m_player->IsHuman()) {
        for (Contract *& contract : m_managedContracts) {
            contract->CancelContract();
        }
    }
}

// Linux XP2 RVA 0x201f470
void Manager::RecruitUnits(GameCore::AI::Control::ControlPriority priority,
                           GameCore::IDType id,
                           GameCore::AI::Control::UnitEvaluator * evaluator,
                           int value,
                           bool overrideLocks) const {
    if (!evaluator) return;

    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > availableUnits;
    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == GameCore::INVALID_ID && !it->HasProcessedTurn() &&
            !it->IsDelayedDeath()) {
            availableUnits.push_back(&*it);
        }
    }

    GameCore::Unit::Commands::Request exitFormation;
    GameCore::Unit::Commands::ExitFormation::MakeRequests(&exitFormation);
    if (evaluator->ChooseUnitsFrom(availableUnits)) {
        for (GameCore::Unit::Instance * unit : availableUnits) {
            unit->SetAiController(id);
            if (unit->GetFormation()->GetUnitCount() > 1) {
                for (unsigned int unitId : unit->GetFormation()->GetUnits()) {
                    if (unitId != unit->GetID()) {
                        auto* formationUnit = kPlayerUnits.Find(unitId);
                        if (formationUnit && formationUnit->GetAiController() != GameCore::INVALID_ID &&
                            GameCore::Unit::Commands::Manager::Edit().CanStart(unit, exitFormation, false, nullptr)) {
                            GameCore::Unit::Commands::Manager::Edit().Start(unit, exitFormation);
                        }
                    }
                }
            }
        }
    }

    if (evaluator->IsDoneRecruiting()) return;

    GameCore::IdList controllerUnits;
    controllerUnits.clear();
    availableUnits.clear();
    controllerUnits = m_player->GetSignals().OnRequestUnits.Dispatch(
        priority, value, overrideLocks, id);
    ASL::StdLib::Sort::sort(controllerUnits.begin(), controllerUnits.end());

    for (auto unitIt = controllerUnits.begin(); unitIt != controllerUnits.end(); ++unitIt) {
        GameCore::Unit::Instance * unit = m_player->GetUnits().Find(*unitIt);
        if (unit && !unit->HasProcessedTurn() && !unit->IsDelayedDeath()) {
            availableUnits.push_back(unit);
        }
    }

    if (availableUnits.size() != 0 && evaluator->ChooseUnitsFrom(availableUnits)) {
        for (GameCore::Unit::Instance * it : availableUnits) {
            it->SetAiController(id);
            if (it->GetFormation()->GetUnitCount() > 1 &&
                GameCore::Unit::Commands::Manager::Edit().CanStart(it, exitFormation, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(it, exitFormation);
            }
        }
    }
}

// Linux XP2 RVA 0x201e480
void Manager::DestroyController(GameCore::IDType controlId) {
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}

// Linux XP2 RVA 0x201e410
GameCore::AI::Control::Instance * Manager::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    if (m_bInitialized.get()) {
        GameCore::AI::Control::Instance * controller;
        GameCore::IDType controlId = m_controllers.Add(&controller);
        if (!controller->Initialize(controlId, functionoid)) {
            m_controllers.Remove(controlId);
            controller = nullptr;
        }
        return controller;
    }
    return nullptr;
}

// Linux XP2 RVA 0x201e4d0
void Manager::FreeUnits(GameCore::IDType controlId) {
    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == controlId) it->SetAiController(GameCore::INVALID_ID);
    }
}

// Linux XP2 RVA 0x201e660
void Manager::BeginTurn() {
    Context::Globals::GetGame()->GetGlobalAi().ProcessAi();
    m_hasOutOfTurnProcessing = false;
    m_hasOutOfTurnProcessing = m_player->GetSignals().OnStartNewTurn.Dispatch(
        ControlPriority::CP_INVALID_PRIORITY);

    for (auto it = m_controllers.Begin(); it != m_controllers.End(); ++it) {
        if (!it->IsValid()) it->MarkForDestroy();
    }

    for (auto it = m_controllers.Begin(); it != m_controllers.End();) {
        if (it->ShouldDestroy()) {
            m_destroying = it->GetID();
            FreeUnits(it->GetID());
            it = m_controllers.Remove(it);
            m_destroying = GameCore::INVALID_ID;
        } else {
            ++it;
        }
    }
    Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
}

// Linux XP2 RVA 0x201e880
void Manager::DoTurnActivate(bool isFirstActivation) {
    SetStartTurnTime();
    GameCore::Game::GetInstance().IncrementGameStateLock();
    m_bRunningAsHuman = m_player->IsHuman();
    if (!m_bRunningAsHuman.get() && !m_player->IsHuman()) {
        Context::Globals::GetGame()->GetGlobalAi().ProcessAi();
    }
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();

    auto continueProcessing = [] {
        return GameCore::AI::OffTurnProcessingStatus::PROCESSED_CONTINUE;
    };
    int processCount = 0;
    const int MAX_PROCESS_LOOPS = 25;
    while (m_player->GetSignals().OnOffTurnProcessing.Dispatch(continueProcessing) &&
           processCount++ < MAX_PROCESS_LOOPS) {
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    }
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();

    m_hasOutOfTurnProcessing = false;
    GameCore::Game::GetInstance().DecrementGameStateLock();

    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() != GameCore::INVALID_ID && !Find(it->GetAiController())) {
            it->SetAiController(GameCore::INVALID_ID);
        }
    }

    m_currentPriority = ControlPriority::CP_STRATEGIC_PRIORITY;
    while (static_cast<int>(m_currentPriority.get()) >= 0) {
        for (auto & activator : m_activationFunctions) {
            activator(m_currentPriority.get(), isFirstActivation);
        }
        m_currentPriority = static_cast<ControlPriority>(
            static_cast<int>(m_currentPriority.get()) - 1);
    }
    m_currentPriority = ControlPriority::CP_STRATEGIC_PRIORITY;

    Reporting::Event::Send(0xa235ddf7u, static_cast<int>(m_player->GetID()));
}

// Linux XP2 RVA 0x201eb70
void Manager::DoTurn() {
    if (m_player->IsTurnActive()) {
        if (m_bRunningAsHuman.get() && !m_player->IsHuman()) {
            DoTurnDeactivate(false);
            DoTurnActivate(false);
        }

        while (static_cast<int>(m_currentPriority.get()) >= 0) {
            bool priorityFinished = true;
            for (auto & turn : m_turnFunctions) {
                priorityFinished &= turn(m_currentPriority.get());
            }
            if (priorityFinished && static_cast<int>(m_currentPriority.get()) >= 0) {
                for (auto & deactivator : m_deactivationFunctions) {
                    deactivator(m_currentPriority.get());
                }
                m_currentPriority = static_cast<ControlPriority>(
                    static_cast<int>(m_currentPriority.get()) - 1);
            }

            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
            if (m_player->IsHuman() && m_currentPriority == ControlPriority::CP_INVALID_PRIORITY) {
                Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
            }
        }
    } else if (!m_bSyncTurns.get()) {
        m_hasOutOfTurnProcessing = m_player->GetSignals().OnOffTurnProcessing.Dispatch(
            std::function<GameCore::AI::OffTurnProcessingStatus()>([] {
                return GameCore::AI::OffTurnProcessingStatus::PROCESSED_STOP;
            }));
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    }
}

// Linux XP2 RVA 0x201edb0
void Manager::DoTurnDeactivate(bool finishProcessingFirst) {
    if (finishProcessingFirst) {
        do {
            if (static_cast<int>(m_currentPriority.get()) < 0) break;
            bool priorityFinished = true;
            for (auto & turn : m_turnFunctions) {
                priorityFinished &= turn(m_currentPriority.get());
            }
            if (priorityFinished && static_cast<int>(m_currentPriority.get()) >= 0) {
                for (auto & deactivator : m_deactivationFunctions) {
                    deactivator(m_currentPriority.get());
                }
                m_currentPriority = static_cast<ControlPriority>(
                    static_cast<int>(m_currentPriority.get()) - 1);
            }
        } while (finishProcessingFirst);
    }

    m_player->GetSignals().OnDoTurnDeactivate.Dispatch(ControlPriority::CP_INVALID_PRIORITY);

    if (finishProcessingFirst) {
        for (auto it = m_controllers.Begin(); it != m_controllers.End();) {
            if (it->ShouldDestroy()) {
                m_destroying = it->GetID();
                FreeUnits(it->GetID());
                it = m_controllers.Remove(it);
                m_destroying = GameCore::INVALID_ID;
            } else {
                ++it;
            }
        }
    }

    if (!m_bRunningAsHuman.get() && !m_player->IsHuman()) {
        Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
    }
    TurnComplete();
}

// Linux XP2 RVA 0x201f100
void Manager::RemoveContract(GameCore::IDType id) {
    m_managedContracts.erase(
        std::remove_if(m_managedContracts.begin(), m_managedContracts.end(),
            [id](const Contract * contract) {
                return contract && contract->GetId() == id;
            }));
}

// Linux XP2 RVA 0x201d810
void Manager::Uninitialize() {
    m_syncArchive.SetID(GameCore::INVALID_ID);
    while (m_controllers.Size()) {
        auto controller = m_controllers.Begin();
        m_controllers.Remove(controller->GetID());
    }
    if (m_player) {
        m_player->GetSignals().OnUnitCreated.Unsubscribe(m_unitCreatedHandle);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Unsubscribe(m_connectionSignal);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Unsubscribe(m_disconnectionSignal);
    }
    m_player = nullptr;
    m_hasOutOfTurnProcessing = false;
    m_bInitialized = false;
    m_currentPriority = ControlPriority::CP_INVALID_PRIORITY;
    m_destroying = GameCore::INVALID_ID;
    // Destroying a contract removes it from this vector, so restart after each delete.
retryManagedContracts:
    if (m_managedContracts.size() > 0) {
        for (Contract *& contract : m_managedContracts) {
            if (contract) {
                delete contract;
                goto retryManagedContracts;
            }
        }
        m_managedContracts.size();
    }
    m_managedContracts.clear();
}

// Linux XP2 RVA 0x201cf80
void Manager::Write(Serialization::OStream & stream) const {
    unsigned int version = 2;
    stream << version;
    stream << m_player->GetID();
    stream << m_currentPriority;
    stream << m_controllers;
    stream << m_hasOutOfTurnProcessing;
    stream << m_bRunningAsHuman;
    stream << m_managedContracts.size();
    for (Contract * const & contract : m_managedContracts) {
        if (!contract) {
            stream << int(-1);
        } else {
            Serialization::EnumToStream(stream, contract->m_contractType);
            stream << *contract;
        }
    }
}

// Linux XP2 RVA 0x201d0c0
void Manager::Read(Serialization::IStream & stream) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    Initialize(m_player);
    InitArchive();
    stream >> m_currentPriority;
    stream >> m_controllers;
    stream >> m_hasOutOfTurnProcessing;
    Serialization::ReadVersioned(stream, m_bRunningAsHuman.edit(), version, 2, false);
    int numContracts;
    stream >> numContracts;
    m_managedContracts.reserve(numContracts);
    for (int i = 0; i < numContracts; ++i) {
        GameCore::AI::Control::ContractType contractType;
        Serialization::EnumFromStream(stream, contractType);
        if (contractType != static_cast<GameCore::AI::Control::ContractType>(-1)) {
            Contract * contract = GameCore::Context::Globals::GetGame()->GetGlobalAi()
                .GetControlFactory().CreateRawContract(contractType);
            stream >> *contract;
            m_managedContracts.push_back(contract);
        }
    }
    const GameCore::Configuration::Game::Instance & kConfiguration =
        *GameCore::Context::Globals::GetConfiguration();
    m_bSyncTurns = kConfiguration.IsNetworkMultiplayer();
    m_bInitialized = true;
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

template Signals::CollectorFirstValid<PlotCoord>::CollectorFirstValid();
template Signals::CollectorVector<::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>>::CollectorVector();

// Linux XP2 RVA 0x2026f80
Signals::CollectorOne::CollectorOne()
    : m_result(false) {}

// Linux XP2 RVA 0x2026f90
auto Signals::CollectorOne::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027000
bool Signals::CollectorOne::operator()(AI::OffTurnProcessingStatus res) {
    m_result |= res != AI::OffTurnProcessingStatus::NOT_PROCESSED;
    return res != AI::OffTurnProcessingStatus::PROCESSED_STOP;
}

} // namespace GameCore::Player

template GameCore::Message::CollectorOr<bool>::CollectorOr();

// Linux XP2 RVA 0x213d5d0
bool GameCore::AI::Control::UnitEvaluator::IsDoneRecruiting() const {
    return false;
}
