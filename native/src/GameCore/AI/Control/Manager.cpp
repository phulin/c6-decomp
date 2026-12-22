#include "GameCore/Player/ComponentID.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201d690
Manager::~Manager() {
    Uninitialize();
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x2018e10
bool GameCore::AI::Control::Manager::IsInitialized() const { return m_bInitialized.get(); }

// Linux XP2 RVA 0x2a0d560
bool GameCore::AI::Control::Manager::HasOutOfTurnProcessing() const { return m_hasOutOfTurnProcessing.get(); }

namespace GameCore::AI::Control {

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

// Linux XP2 RVA 0x201f2b0
GameCore::PlayerTypes Manager::GetPlayer() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x201f020
bool Manager::IsDoneTurn() const {
    return m_currentPriority == ControlPriority::CP_INVALID_PRIORITY;
}

// Linux XP2 RVA 0x201e480
void Manager::DestroyController(GameCore::IDType controlId) {
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}

// Linux XP2 RVA 0x201e590
void Manager::DestroyController(GameCore::AI::Control::Instance * controller) {
    GameCore::IDType controlId = controller->GetID();
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}

// Linux XP2 RVA 0x201e410
GameCore::AI::Control::Instance * Manager::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    if (!m_bInitialized.get()) return nullptr;

    GameCore::AI::Control::Instance * controller;
    GameCore::IDType controlId = m_controllers.Add(&controller);
    if (!controller->Initialize(controlId, functionoid)) {
        m_controllers.Remove(controlId);
        controller = nullptr;
    }
    return controller;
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
    int processCount = -1;
    const int MAX_PROCESS_LOOPS = 25;
    while (true) {
        if (m_player->GetSignals().OnOffTurnProcessing.Dispatch(continueProcessing)) {
            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
            ++processCount;
            if (processCount < MAX_PROCESS_LOOPS) continue;
        } else {
            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        }
        break;
    }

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

    Reporting::Event::Send(Reporting::Event::Type(0xa235ddf7u), static_cast<int>(m_player->GetID()));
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


} // namespace GameCore::AI::Control
