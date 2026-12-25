#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/UnitAutomateTypes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Platform/Memory.hpp"

#include <algorithm>
#include <cstdint>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da1260
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(
        GameCore::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2da1280
Manager& Manager::Edit() {
    return *static_cast<Manager*>(
        GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2da12a0
void Manager::RegisterComponent(const char* pszComponentID,
                                GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2da1320
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.cpp",
        37, 51, 0) Manager();
}

// Linux XP2 RVA 0x2da13b0
void Manager::Initialize(GameCore::Game::IInstance*) {
    Uninitialize();
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        0x7dcfa3eau, L"UnitOperations.log", 0,
        "Game Turn, Mode, Player, Unit, Operation");
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(
        0x7dcfa3eau,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    const auto& definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    m_aHandlers.resize(definitions.size(), nullptr);
}

// Linux XP2 RVA 0x2da1450
void Manager::Uninitialize() {
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it) {
        if (*it) {
            delete *it;
        }
    }
    m_aHandlers.clear();
    m_kHandlerMap.clear();
}

// Linux XP2 RVA 0x2da14b0
void Manager::Reset() {}

// Linux XP2 RVA 0x2da14c0
bool Manager::Register(BaseHandler* pkHandler) {
    if (!pkHandler) {
        return false;
    }

    const auto* definition =
        GameCore::Definitions::GetUnitOperationDefinitions().Find(pkHandler->GetHash());
    if (!definition) {
        if (auto* logFile = GameCore::Context::Globals::GetLogging()->GetLogFile(0x7dcfa3eau)) {
            if (logFile->IsEnabled()) {
                logFile->Message("Unit operation handler %08x, is disabled", pkHandler->GetHash());
            }
        }
        delete pkHandler;
        return false;
    }

    const auto index = definition->GetCollectionIndex();
    if (m_aHandlers.size() <= index) {
        m_aHandlers.resize(index + 1, nullptr);
    }
    if (auto* oldHandler = m_aHandlers[index]) {
        delete oldHandler;
    }
    m_aHandlers[index] = pkHandler;
    m_kHandlerMap[static_cast<const uint&>(pkHandler->GetHash())] =
        static_cast<GameCore::UnitOperationTypes>(index);
    pkHandler->m_eOperationType = static_cast<GameCore::UnitOperationTypes>(index);
    return true;
}

// Linux XP2 RVA 0x2da15f0
BaseHandler* Manager::GetHandler(GameCore::UnitOperationTypes eOperation) {
    const GameCore::HashID operation(static_cast<int>(eOperation));
    if (operation.IsIndex()) {
        return m_aHandlers[static_cast<uint>(eOperation)];
    }
    return GetHandlerFromHash(static_cast<GameCore::Unit::Operations::Types::TypeHash>(operation.ID));
}

// Linux XP2 RVA 0x2da1650
const BaseHandler* Manager::GetHandler(GameCore::UnitOperationTypes eOperation) const {
    const GameCore::HashID operation(static_cast<int>(eOperation));
    if (operation.IsIndex()) {
        return m_aHandlers[static_cast<uint>(eOperation)];
    }
    return GetHandlerFromHash(static_cast<GameCore::Unit::Operations::Types::TypeHash>(operation.ID));
}

// Linux XP2 RVA 0x2da16c0
BaseHandler* Manager::GetHandlerFromHash(GameCore::Unit::Operations::Types::TypeHash hOperation) {
    const auto operation = GetHandlerIDFromHash(hOperation);
    return operation == GameCore::UnitOperationTypes::NO_OPERATION ? nullptr : GetHandler(operation);
}

// Linux XP2 RVA 0x2da16f0
const BaseHandler* Manager::GetHandlerFromHash(
    GameCore::Unit::Operations::Types::TypeHash hOperation) const {
    const auto operation = GetHandlerIDFromHash(hOperation);
    return operation == GameCore::UnitOperationTypes::NO_OPERATION ? nullptr : GetHandler(operation);
}

// Linux XP2 RVA 0x2da1720
GameCore::UnitOperationTypes Manager::GetHandlerIDFromHash(
    GameCore::Unit::Operations::Types::TypeHash hOperation) const {
    const auto it = m_kHandlerMap.find(hOperation);
    return it != m_kHandlerMap.end() ? (*it).second : GameCore::UnitOperationTypes::NO_OPERATION;
}

// Linux XP2 RVA 0x2da1780
GameCore::Unit::Operations::Types::TypeHash Manager::GetHandlerHash(
    GameCore::UnitOperationTypes eOperation) const {
    const GameCore::HashID operation(static_cast<int>(eOperation));
    if (!operation.IsIndex()) {
        return static_cast<GameCore::Unit::Operations::Types::TypeHash>(eOperation);
    }

    const auto index = static_cast<uint>(eOperation);
    if (index >= m_aHandlers.size()) {
        return static_cast<GameCore::Unit::Operations::Types::TypeHash>(0);
    }
    return static_cast<GameCore::Unit::Operations::Types::TypeHash>(m_aHandlers[index]->GetHash());
}

// Linux XP2 RVA 0x2da16b0
const char* Manager::GetHandlerName(GameCore::UnitOperationTypes eOperation) const {
    return GameCore::Types::GetName(eOperation);
}

// Linux XP2 RVA 0x2da24d0
bool Manager::ShouldShowMoves(GameCore::Unit::Instance*) const {
    GameCore::Context::Globals::GetConfiguration()->IsQuickMovement();
    return false;
}

// Linux XP2 RVA 0x2da2ae0
bool Manager::IsDoingPartialMove(GameCore::Unit::Instance*) const {
    return false;
}

// Linux XP2 RVA 0x2da17e0
void Manager::SetAutomateType(GameCore::Unit::Instance* pkUnit,
                              GameCore::UnitAutomateTypes eNewValue) {
    if (pkUnit->GetAutomateType() == eNewValue) {
        return;
    }
    CopyAssignment(pkUnit->m_eAutomation, eNewValue);
    Clear(pkUnit);
    SetActivityType(pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
}

// Linux XP2 RVA 0x2da1840
void Manager::SetActivityType(GameCore::Unit::Instance* pkUnit,
                              GameCore::UnitActivityTypes eNewValue) {
    if (pkUnit->GetActivityType() == eNewValue) {
        return;
    }
    CopyAssignment(pkUnit->m_eActivity, eNewValue);
    Reporting::Event::Send(Reporting::Event::Type(0xe23b112du),
                           pkUnit->GetComponentID(), static_cast<int>(eNewValue));
}

// Linux XP2 RVA 0x2da18b0
void Manager::UpdateAutomation(GameCore::Unit::Instance* pkUnit) {
    SetTimer(pkUnit, 0);
    const auto* node = pkUnit->m_kOperations.get().Front();
    if (!node || pkUnit->IsDelayedDeath()) {
        return;
    }

    auto* handler = GetHandler(node->eOperation);
    StartData data;
    if (handler->CheckAutoStart(pkUnit, *node, data)) {
        Activate(pkUnit);
    } else if (data.bDelete) {
        Clear(pkUnit);
    }
}

// Linux XP2 RVA 0x2da1960
void Manager::TurnStartCheck(GameCore::Unit::Instance* pkUnit) {
    SetTimer(pkUnit, 0);
    const auto* node = pkUnit->m_kOperations.get().Front();
    if (!node || pkUnit->IsDelayedDeath()) {
        return;
    }

    if (GetHandler(node->eOperation)->TurnStartCheck(pkUnit)) {
        PopFront(pkUnit);
    }
}

// Linux XP2 RVA 0x2da19e0
void Manager::GetPushNodeDefaults(GameCore::Unit::Operations::Node& kOperationNode,
                                  GameCore::Unit::Instance* pkUnit) const {
    kOperationNode.iPushTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkUnit) {
        kOperationNode.kPreOperationState.eActivity = pkUnit->GetActivityType();
        kOperationNode.kPreOperationState.eAutomation = pkUnit->GetAutomateType();
    }
}

// Linux XP2 RVA 0x2da1a20
void Manager::Add(GameCore::Unit::Instance* pkUnit,
                  const GameCore::Unit::Operations::Request& kInputRequest,
                  GameCore::Unit::Operations::InsertMode eInsertMode) {
    Node node;
    const bool clear = eInsertMode == GameCore::Unit::Operations::CLEAR ||
        (eInsertMode == GameCore::Unit::Operations::USE_REQUEST && !kInputRequest.bAppend);
    if (clear) {
        Clear(pkUnit);
    }
    if (kInputRequest.bFromUser) {
        SetAutomateType(pkUnit, GameCore::UnitAutomateTypes::NO_AUTOMATE);
    }

    auto* pkHandler = GetHandler(kInputRequest.eOperation);
    if (!pkHandler) {
        return;
    }

    auto* pLog = GameCore::Context::Globals::GetLogging()->GetLogFile(0x7dcfa3eau);
    if (pLog && pLog->IsEnabled()) {
        pLog->Message("%03d, Adding, %d, %s (%d), %s (%d)",
                      GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                      pkUnit->GetOwner(), GameCore::Types::GetName(pkUnit->GetType()),
                      pkUnit->GetID(), GetHandlerName(kInputRequest.eOperation),
                      static_cast<int>(kInputRequest.eOperation));
    }

    Request request(kInputRequest);
    if (!pkHandler->CheckInsert(pkUnit, request)) {
        return;
    }
    node.eOperation = request.eOperation;
    node.eDirective = request.eDirective;
    node.pkParameters = request.pkParameters;
    node.iFlags = request.iFlags;
    GetPushNodeDefaults(node, pkUnit);
    InsertAtEnd(pkUnit, node, clear);
    if (request.bFromUser &&
        pkUnit->GetOwner() == GameCore::Context::Globals::GetGame()->GetLocalPlayer()) {
        Reporting::Event::Send(Reporting::Event::Type(0x7b4264e9u), pkUnit->GetComponentID());
    }
}

// Linux XP2 RVA 0x2da1cc0
void Manager::PopFront(GameCore::Unit::Instance* pkUnit) {
    const auto& queue = pkUnit->m_kOperations.get();
    const auto* node = queue.Front();
    if (!node) {
        return;
    }

    auto* handler = GetHandler(node->eOperation);
    const uint hOperation = handler->GetHash();
    (void)hOperation;
    if (!handler->Deactivate(pkUnit, *node)) {
        DeleteNode(pkUnit, node);
    }
    if (queue.GetSize() == 0) {
        Reporting::Event::Send(Reporting::Event::Type(0x383669f1u), pkUnit->GetComponentID());
    }
}

// Linux XP2 RVA 0x2da1d70
void Manager::Continue(GameCore::Unit::Instance* pkUnit, ProcessingData& kData) {
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    (void)pkMap;
    kData.iSteps = 0;
    kData.iETA = -1;
    kData.bDone = false;
    kData.bAction = false;
    auto* pkFormation = pkUnit->EditFormation();
    if (pkFormation) {
        pkFormation->ClearPathCache();
        kData.kLastValidLocation = pkFormation->GetLocation();
    }

    bool bContinueMissionRestart;
    do {
        bContinueMissionRestart = false;
        kData.bDone = false;
        kData.bAction = false;
        if (pkFormation) {
            pkFormation->SetEvaluatingOperation(true);
        }
        const auto& queue = pkUnit->m_kOperations.get();
        if (queue.IsEmpty()) {
            SetActivityType(pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
            break;
        }
        if (kData.iSteps > 99) {
            break;
        }

        const auto* pkOperationData = queue.Front();
        (void)pkOperationData;
        if (!kData.bDone && (pkUnit->CanMove() || pkFormation->CanMove()) &&
            !IsDoingPartialMove(pkUnit)) {
            const auto& kNode = *queue.Front();
            auto* pkHandler = GetHandler(kNode.eOperation);
            if (pkHandler->Update(pkUnit, kNode, kData)) {
                break;
            }
        }

        if (!kData.bSegmentDone && !kData.bDone && !queue.IsEmpty()) {
            const auto* currentNode = queue.Front();
            GetHandler(currentNode->eOperation)->CheckComplete(pkUnit, *currentNode, kData);
        }
        if (queue.IsEmpty()) {
            break;
        }

        if (kData.bAction &&
            (kData.bDone || kData.bSegmentDone || !pkFormation->CanMove()) &&
            GameCore::Context::Globals::GetPlayerVisibility().IsVisibleToAnyHuman(
                pkUnit->GetLocation())) {
            UpdateTimer(pkUnit, kData.iSteps);
            if (ShouldShowMoves(pkUnit)) {
                if (GameCore::Context::Globals::GetLocalObserver() !=
                        GameCore::PlayerTypes::NO_PLAYER &&
                    pkUnit->GetOwner() != GameCore::Context::Globals::GetLocalObserver() &&
                    GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(
                        pkUnit->GetLocation())) {
                    Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu),
                                           pkUnit->GetX(), pkUnit->GetY());
                }
            }
        }
        if (kData.bDone) {
            const auto* currentNode = queue.Front();
            auto* handler = GetHandler(currentNode->eOperation);
            handler->TimerComplete(pkUnit, *currentNode, kData);
            GameCore::Unit::Placement::CompleteMovement(pkUnit);
            break;
        }
        if (!kData.bSegmentDone && pkFormation->CanMove() && !IsDoingPartialMove(pkUnit)) {
            ++kData.iSteps;
            bContinueMissionRestart = true;
        } else {
            GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
            Reporting::Event::Send(Reporting::Event::Type(0xcb0345f1u), pkUnit->GetComponentID(),
                                   GetHandler(queue.Front()->eOperation)->GetHash(), 0);
        }
    } while (bContinueMissionRestart);
    if (pkFormation) {
        pkFormation->SetEvaluatingOperation(false);
    }
}

// Linux XP2 RVA 0x2da20f0
bool Manager::CanStart(const GameCore::Unit::Instance* pkUnit,
                       const GameCore::Unit::Operations::Operation& kOperation,
                       const GameCore::Map::Plot::Instance* pkPlot, bool bIsExclusionTest,
                       GameCore::Unit::Operations::ResultsType* pkResults) const {
    if (pkUnit->IsBusy()) {
        return false;
    }
    if (!bIsExclusionTest && !GameCore::Phase::Processor::IsAllowTacticalCommands(
                                 pkUnit->GetOwner())) {
        return false;
    }

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!bIsExclusionTest) {
        if (!player.IsTurnActive() &&
            GameCore::Player::Processor::GetPlayerProcessingAutomation() != player.GetID()) {
            return false;
        }
    }

    const auto& game = GameCore::Game::GetInstance();
    if (!bIsExclusionTest) {
        if (player.IsHuman() && game.IsPaused()) {
            return false;
        }
    }

    const auto& queue = pkUnit->GetOperationQueue();
    if (queue.GetSize() != 0 &&
        !CanCurrentOperationBeInterrupted(pkUnit, kOperation.eOperation)) {
        return false;
    }
    if (pkUnit->IsOperationDisabled(kOperation.eOperation)) {
        return false;
    }

    if (auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem()) {
        GameCore::Lua::Args::Handle args;
        args->Push(static_cast<int>(pkUnit->GetOwner()));
        args->Push(static_cast<int>(pkUnit->GetID()));
        args->Push(static_cast<int>(kOperation.eOperation));
        bool result = false;
        if (GameCore::Lua::Utility::CallTestAll(
                scriptSystem, "CanStartOperation", args.get(), result) && !result) {
            return false;
        }
    }

    if (!pkPlot) {
        pkPlot = pkUnit->GetPlot();
        if (!pkPlot) {
            return false;
        }
    }
    return GetHandler(kOperation.eOperation)->CanStart(
        pkUnit, kOperation, pkPlot, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2da2340
void Manager::Start(GameCore::Unit::Instance* pkUnit, StartData& kData) {
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto origin = pkUnit->GetLocation();
    SetActivityType(pkUnit, pkUnit->CanMove() ? GameCore::UnitActivityTypes::ACTIVITY_OPERATION
                                              : GameCore::UnitActivityTypes::ACTIVITY_HOLD);
    const auto* node = pkUnit->m_kOperations.get().Front();
    GetHandler(node->eOperation)->Start(pkUnit, *node, kData);
    if (!pkUnit->m_kOperations.get().IsEmpty() && kData.bAction && pkUnit->IsHuman() &&
        origin.IsValid() &&
        GameCore::Context::Globals::GetPlayerVisibility().IsVisibleToAnyHuman(origin)) {
        UpdateTimer(pkUnit, 0);
    }
}

// Linux XP2 RVA 0x2da2440
const GameCore::Map::Plot::Instance* Manager::GetTargetPlot(
    GameCore::Unit::Instance* pkUnit) const {
    const auto& queue = pkUnit->m_kOperations.get();
    uint index = queue.GetSize();
    while (index > 0) {
        --index;
        const auto* node = queue.GetAt(index);
        const auto* handler = GetHandler(node->eOperation);
        if (const auto* plot = handler->GetTargetPlot(pkUnit, *node)) {
            return plot;
        }
    }
    return pkUnit->GetPlot();
}

// Linux XP2 RVA 0x2da24f0
int Manager::CalculateTimer(GameCore::Unit::Instance* pkUnit, int iSteps) {
    const auto& queue = pkUnit->m_kOperations.get();
    if (!pkUnit->IsHuman() && !ShouldShowMoves(pkUnit)) {
        return 0;
    }

    const auto* node = queue.Front();
    if (!node) {
        return 0;
    }
    auto timer = GetHandler(node->eOperation)->CalculateTimer(pkUnit, *node, 1, iSteps);
    if (pkUnit->IsHuman() && pkUnit->IsAutomated()) {
        return timer >= 2 ? 1 : timer;
    }
    return timer;
}

// Linux XP2 RVA 0x2da25a0
void Manager::UpdateTimer(GameCore::Unit::Instance* pkUnit, int iSteps) {
    SetTimer(pkUnit, CalculateTimer(pkUnit, iSteps));
}

// Linux XP2 RVA 0x2da25d0
const Node* Manager::GetNodeData(GameCore::Unit::Instance* pkUnit, int iNodeIndex) const {
    return pkUnit->m_kOperations.get().GetAt(static_cast<uint>(iNodeIndex));
}

// Linux XP2 RVA 0x2da25e0
void Manager::InsertAtEnd(GameCore::Unit::Instance* pkUnit, const Node& kOperation, bool bStart) {
    auto& queue = pkUnit->m_kOperations.edit();
    queue.PushBack(kOperation);
    Reporting::Event::Send(Reporting::Event::Type(0x15c35863u),
                           pkUnit->GetComponentID(), static_cast<int>(kOperation.eOperation));
    if (queue.GetSize() == 1 && bStart) {
        Activate(pkUnit);
    }
}

// Linux XP2 RVA 0x2da2680
void Manager::DeleteNode(GameCore::Unit::Instance* pkUnit, const Node* pkNode) {
    auto& queue = pkUnit->m_kOperations.edit();
    if (queue.Front() == pkNode) {
        Deactivate(pkUnit);
    }
    queue.Remove(pkNode);
    if (queue.GetSize() == 0 && pkUnit->EditFormation()) {
        pkUnit->EditFormation()->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da2710
void Manager::Clear(GameCore::Unit::Instance* pkUnit) {
    const auto& queue = pkUnit->m_kOperations.get();
    if (queue.GetSize() == 0) {
        return;
    }
    Deactivate(pkUnit);
    while (queue.GetSize() != 0) {
        PopFront(pkUnit);
    }
    if (pkUnit->EditFormation()) {
        pkUnit->EditFormation()->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da2790
void Manager::Activate(GameCore::Unit::Instance* pkUnit) {
    const auto& queue = pkUnit->m_kOperations.get();
    if (queue.GetSize() == 0 || pkUnit->IsBusy()) {
        return;
    }

    for (;;) {
        const auto activity = pkUnit->GetActivityType();
        if (activity == GameCore::UnitActivityTypes::ACTIVITY_OPERATION) {
            ProcessingData data;
            Continue(pkUnit, data);
            if (data.bDone) {
                PopFront(pkUnit);
            } else {
                return;
            }
        } else if (const auto* node = queue.Front();
                   CanStart(pkUnit, *node, pkUnit->GetPlot(), false, nullptr)) {
            StartData data;
            Start(pkUnit, data);
            if (data.bDelete) {
                PopFront(pkUnit);
            } else if (pkUnit->GetActivityType() != GameCore::UnitActivityTypes::ACTIVITY_OPERATION) {
                return;
            }
        } else {
            auto* pLog = GameCore::Context::Globals::GetLogging()->GetLogFile(0x7dcfa3eau);
            if (pLog && pLog->IsEnabled()) {
                pLog->Message("%03d, Can't Start, %d, %s (%d), %s (%d)",
                              GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                              pkUnit->GetOwner(), GameCore::Types::GetName(pkUnit->GetType()),
                              pkUnit->GetID(), GetHandlerName(node->eOperation),
                              static_cast<int>(node->eOperation));
            }
            if (!pkUnit->HasMoved() || node->iPushTurn <
                GameCore::Game::GetInstance().GetCurrentGameTurn()) {
                PopFront(pkUnit);
            } else {
                return;
            }
        }

        if (pkUnit->IsDelayedDeath() || pkUnit->GetOperationQueue().IsEmpty()) {
            return;
        }
    }
}

// Linux XP2 RVA 0x2da29c0
void Manager::Deactivate(GameCore::Unit::Instance* pkUnit) {
    if (pkUnit->m_kOperations.get().GetSize() == 0) {
        return;
    }
    if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_OPERATION) {
        SetActivityType(pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
    }
    SetTimer(pkUnit, 0);
}

// Linux XP2 RVA 0x2da2a20
void Manager::SetTimer(GameCore::Unit::Instance* pkUnit, int iValue) {
    CopyAssignment(pkUnit->m_iOperationTimer, iValue);
}

// Linux XP2 RVA 0x2da2a40
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>& Manager::GetQueue(
    GameCore::Unit::Instance* pkUnit) {
    return pkUnit->m_kOperations.edit();
}

// Linux XP2 RVA 0x2da2a50
const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>& Manager::GetQueue(
    GameCore::Unit::Instance* pkUnit) const {
    return pkUnit->m_kOperations.get();
}

// Linux XP2 RVA 0x2da2a60
bool Manager::CanCurrentOperationBeInterrupted(
    const GameCore::Unit::Instance* pkUnit,
    GameCore::UnitOperationTypes eInterruptingOperation) const {
    if (pkUnit->GetOperationQueue().GetSize() == 0) {
        return true;
    }
    if (!pkUnit->GetOperationQueue().GetAt(0)) {
        return true;
    }
    const auto* node = pkUnit->GetOperationQueue().GetAt(0);
    if (node->eOperation == eInterruptingOperation) {
        return true;
    }
    const auto* handler = GetHandler(node->eOperation);
    return !handler || handler->CanBeInterrupted();
}

// Linux XP2 RVA 0x2da2af0
bool Manager::MakeRequest(GameCore::Unit::Operations::Types::TypeHash hOperation,
                          const ::Data::TypedVariantMap& kParameters,
                          GameCore::Unit::Operations::Request* pkRequest) const {
    pkRequest->eOperation = GetHandlerIDFromHash(hOperation);
    if (pkRequest->eOperation == GameCore::UnitOperationTypes::NO_OPERATION) {
        return false;
    }
    const auto* handler = GetHandler(pkRequest->eOperation);
    return handler && handler->MakeRequest(kParameters, pkRequest);
}

// Linux XP2 RVA 0x2da2b50
GameCore::SharedParameters::InstanceRef Manager::MakeParameters(
    GameCore::UnitOperationTypes eOperation) const {
    const auto* handler = GetHandler(eOperation);
    return handler ? handler->MakeParameters() : GameCore::SharedParameters::InstanceRef{};
}

// Linux XP2 RVA 0x2da2b90
bool Manager::HoldCycling(const GameCore::Unit::Instance* pkUnit) {
    const auto& definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it) {
        if (!*it) {
            continue;
        }
        const auto* definition = definitions.Find((*it)->GetHash());
        if (!definition || !definition->IsHoldCycling()) {
            continue;
        }

        Operation operation;
        Data::TypedVariantMap results;
        operation.eOperation = GetHandlerIDFromHash(static_cast<GameCore::Unit::Operations::Types::TypeHash>((*it)->GetHash()));
        if (CanStart(pkUnit, operation, nullptr, false, &results)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2da2ce0
int Manager::GetTimeToComplete(GameCore::UnitOperationTypes eOperation,
                               GameCore::Unit::Instance* pkUnit) const {
    const auto& definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    return GetHandlerFromHash(static_cast<GameCore::Unit::Operations::Types::TypeHash>(
               definitions.At(static_cast<uint>(eOperation))->GetTypeHash()))
        ->GetTimeToComplete(pkUnit);
}

// Linux XP2 RVA 0x2da30a0
StartData::StartData() : bDelete(false), bAction(false) {}

// Linux XP2 RVA 0x2da3200
ProcessingData::ProcessingData()
    : iSteps(0), iETA(0), kLastValidLocation(), bDone(false), bSegmentDone(false), bAction(false),
      bTeleported(false) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c07d18
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x2da2d40
Localization::String Manager::GetOperationConfirmationText(
    GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const {
    const auto & definitions = Definitions::GetUnitOperationDefinitions();
    return GetHandlerFromHash(static_cast<Types::TypeHash>(definitions.At(
        static_cast<uint>(eOperation))->GetTypeHash()))->GetOperationConfirmationText(pkUnit);
}

// Linux XP2 RVA 0x2da2da0
Localization::String Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation,
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    const auto & definitions = Definitions::GetUnitOperationDefinitions();
    return GetHandlerFromHash(static_cast<Types::TypeHash>(definitions.At(
        static_cast<uint>(eOperation))->GetTypeHash()))->GetOperationDetailText(pkUnit, pkPlot);
}

} // namespace GameCore::Unit::Operations
