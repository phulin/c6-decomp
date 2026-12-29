// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Reconstruction/inc/c6ops.hpp"
#include "Reconstruction/inc/c6prog.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariable.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/AI/BehaviorTree/Manager.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4910
void Manager::InitializePostLoad() {
    for (auto& tree : m_behaviorTrees) tree.InitializePostLoad();
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e4bf0
GameCore::AI::BehaviorTree::BehaviorTree * Manager::CreateOneUseBehaviorTree(const ::String::Basic & treeName, const ::String::Basic & ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4d90
bool Manager::DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id{destroyArchive.GetID()};
    auto& manager = Context::Globals::GetPlayer(id.GetPlayer()).GetBehaviorTreeManager();
    // The archive callback looks up the physical slot, unlike FindById.
    if (!manager.m_behaviorTrees.Find(id.GetID())) return false;
    manager.m_behaviorTrees.Remove(id.GetID());
    return true;
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e5350
void Manager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTriggeredTreesHandler();
    handler.ExecuteAgendaQuery(m_triggeredTrees, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x26e4860
void Manager::InitializeArchive() {
    const Player::ComponentID id{m_player->GetID(), 0, Player::ComponentID::AI_BEHAVIORTREE_MANAGER};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(3);

    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        0xfb86ecbfu,
        L"AI_Behavior_Trees.csv",
        0,
        "Game Turn, Player, System, Tree, Node, Result, Data");
    GameCore::Interfaces::ILoggingManager1* logging =
        GameCore::Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        0xfb86ecbfu,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x26e5300
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    if (player == m_player->GetID() && m_player->IsHuman()) m_behaviorTrees.Destroy();
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4c50
void Manager::RemoveTree(GameCore::IDType id) {
    if (auto* tree = FindById(id)) tree->MarkForDestroy();
}

// Linux XP2 RVA 0x26e4c70
GameCore::AI::BehaviorTree::BehaviorTree* Manager::FindById(GameCore::IDType id) {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// Linux XP2 RVA 0x26e4cb0
const GameCore::AI::BehaviorTree::BehaviorTree* Manager::FindById(GameCore::IDType id) const {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// Linux XP2 RVA 0x26e4c10
void Manager::DestroyTree(GameCore::IDType id, GameCore::IDType operationId) {
    m_behaviorTrees.Remove(id);
    if (operationId != UINT32_MAX)
        m_player->GetMilitaryAI().EndOperation(operationId);
}

// Linux XP2 RVA 0x26e4cf0
FAutoArchive* Manager::CreateBehaviorTree(FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    const GameCore::Player::ComponentID behaviorTreeId{archiveHeader.GetID()};
    auto& player = Context::Globals::GetPlayer(behaviorTreeId.GetPlayer());
    auto& treeManager = player.GetBehaviorTreeManager();
    auto* tree = treeManager.m_behaviorTrees.AddAt(behaviorTreeId.GetID());
    if (tree) {
        tree->GetAutoArchive().load(archiveData);
        tree->m_treeManager = &treeManager;
        tree->SyncDefsToBlackboard();
        return &tree->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x26e4e00
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation) {
        for (auto& tree : m_behaviorTrees)
            tree.Reset(priority, firstActivation);
    }
}

// Linux XP2 RVA 0x26e53a0
void Manager::DoTurnEnd(GameCore::AI::Control::ControlPriority priority) {
    for (auto& tree : m_behaviorTrees)
        tree.DoGameCoreActions(priority);

    bool hasDestroyedTree = true;
    while (hasDestroyedTree) {
        hasDestroyedTree = false;
        for (auto& tree : m_behaviorTrees)
            hasDestroyedTree |= tree.CheckForDestroy(priority);
    }
}

// Linux XP2 RVA 0x26e4ae0
GameCore::AI::BehaviorTree::BehaviorTree* Manager::CreateBehaviorTree(
    const ::String::Basic& treeName,
    const ::String::Basic& ownerName,
    GameCore::AI::BehaviorTree::BehaviorTree* parentTree,
    const char* parentTag) {
    if (parentTree) return nullptr;
    GameCore::AI::BehaviorTree::BehaviorTree* newTree = nullptr;
    if (!m_player->IsHuman()) {
        GameCore::IDType treeId = m_behaviorTrees.Add(&newTree);
        if (newTree) {
            ::String::Basic dataTag;
            dataTag.Format("%d", treeId);
            GameCore::AI::BehaviorTree::Factory::Get().CopyBehaviorTree(
                *newTree, treeName, ownerName, *this);
            if (!newTree->IsInitialized()) {
                m_behaviorTrees.Remove(treeId);
                newTree = nullptr;
            }
            if (newTree) newTree->InitializeTreeId(treeId);
        }
    }
    return newTree;

}

// Linux XP2 RVA 0x26e4ea0
bool Manager::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    bool finished = true;
    for (auto& tree : m_behaviorTrees)
        finished &= tree.Update(priority);

    bool hasDestroyedTree = true;
    while (hasDestroyedTree) {
        hasDestroyedTree = false;
        for (auto& tree : m_behaviorTrees)
            hasDestroyedTree |= tree.CheckForDestroy(priority);
    }
    return finished;
}

// Linux XP2 RVA 0x26e49b0
void Manager::Reset() {
    m_blackboard.edit().Clear();
    m_behaviorTrees.Destroy();
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    if (m_player) {
        m_player->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnAiUnitEvent.Unsubscribe(m_aiEventSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Unsubscribe(m_connectionSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Unsubscribe(m_disconnectionSignal);
    }
    m_triggeredTrees.clear();
}

// Linux XP2 RVA 0x26e4fc0
void Manager::OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis* trigger) {
    if (aiEvent == GameCore::AI::AiEvent::NO_AI_EVENT) return;
    if (static_cast<int>(aiEvent) >= static_cast<int>(m_triggeredTrees.size())) return;

    const auto& eventRef =
        GameCore::Definitions::GetAiEventDefinitions().At(static_cast<int>(aiEvent));
    if (m_triggeredTrees[static_cast<int>(aiEvent)].OpName.IsEmpty()) {
        if (m_triggeredTrees[static_cast<int>(aiEvent)].TreeName.IsEmpty()) return;

        GameCore::AI::BehaviorTree::BehaviorTree* tree;
        {
            ::String::Basic ownerName(eventRef->GetEventType());
            tree = CreateOneUseBehaviorTree((
                m_triggeredTrees[static_cast<int>(aiEvent)].TreeName.c_str()), ownerName);
        }
        if (!tree) return;
        tree->AddToAiControl(
            *m_player,
            static_cast<GameCore::AI::Control::ControlPriority>(m_triggeredTrees[static_cast<int>(aiEvent)].Priority));
        if (!trigger) return;

        const unsigned int controlId = tree->GetControlId();
        for (unsigned int& unitId : trigger->UnitList) {
            GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
            if (!unit) continue;
            unit->SetAiController(controlId);
            GameCore::PlotCoord goal;
            unit->SetAiGoal(goal);
        }
        tree->AssignTrigger(*trigger);
        return;
    }

    GameCore::PlotCoord target;
    if (trigger && trigger->UnitList.size()) {
        GameCore::Unit::Instance* unit =
            m_player->GetUnits().Find(trigger->UnitList[0]);
        if (unit) target = unit->GetLocation();
    }

    GameCore::AI::Operation::Operation* operation =
        m_player->GetMilitaryAI().StartMilitaryOperation(
            GameCore::Utilities::MakeHash(
                m_triggeredTrees[static_cast<int>(aiEvent)].OpName.c_str()),
            target,
            true);
    if (operation) {
        if (trigger) {
            for (unsigned int& unitId : trigger->UnitList) {
                GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
                if (unit) operation->AssignToTeam(unit, 0);
            }
            GameCore::AI::BehaviorTree::BehaviorTree* tree =
                m_behaviorTrees.Find(operation->GetTreeManagerId());
            if (tree) tree->AssignTrigger(*trigger);
        }
        if (!operation->GetTargetPoint().IsValid()) operation->ForceTargetSwitch();
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4060
void Manager::Write(Serialization::OStream& stream) const {
    stream << 1u;
    stream << m_player->GetID();
    stream << m_blackboard;
    stream << m_behaviorTrees;
}

// Linux XP2 RVA 0x26e40e0
void Manager::Read(Serialization::IStream& stream) {
    uint version;
    int player;
    stream >> version;
    stream >> player;
    m_player = &Context::Globals::GetPlayer(static_cast<PlayerTypes>(player));
    stream >> m_blackboard;
    stream >> m_behaviorTrees;
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4150
Manager::Manager()
    : m_syncArchive(*this, "AI::BehaviorTree::Manager", AutoVariable::GetSyncManager()),
      m_blackboard("m_blackboard", m_syncArchive),
      m_player(nullptr) {}

// Linux XP2 RVA 0x26e4460
void Manager::Initialize(Player::Instance* player) {
    m_player = player;
    m_blackboard.edit().Initialize();
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4490
void Manager::InitializeLists() {
    if (GlobalAi::HasAiPersonality(m_player)) {
        auto* db = Context::Globals::GetContext()->GetGameplayDatabase();
        m_treeCountQuery.reset(db->Query(
            "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT ON "
            "BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
        m_treeNodesQuery.reset(db->Query(
            "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeId, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
            "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY "
            "BTN.NodeId", -1));
        m_treeNodeDataQuery.reset(db->Query(
            "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD INNER JOIN "
            "BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName INNER JOIN "
            "NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType INNER JOIN "
            "DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? AND "
            "TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));
        auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTriggeredTreesHandler();
        auto leader = GlobalAi::GetLeaderType(m_player);
        if (leader != LeaderTypes::NO_LEADER) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<uint>(leader))->GetLeaderType();
            handler.ExecuteLeaderQuery(m_triggeredTrees, name, m_player->GetCivilizationType(), m_player->GetHandicap());
        }
    }

    m_turnActivatedSignal = GetOwner()->GetSignals().OnTurnActivate.Subscribe(Message::Slot(this, &Manager::DoTurnActivate));
    m_turnSignal = GetOwner()->GetSignals().OnDoTurn.Subscribe(Message::Slot(this, &Manager::DoTurn));
    m_aiEventSignal = GetOwner()->GetSignals().OnAiUnitEvent.Subscribe(Message::Slot(this, &Manager::OnAiEvent));
    m_connectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        Message::Slot(this, &Manager::OnPlayerConnectionChange));
    m_disconnectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        Message::Slot(this, &Manager::OnPlayerConnectionChange));
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI::BehaviorTree {
Manager::~Manager() = default;
}
