#include "Serialization/BehaviorTreeStream.hpp"
#include "Serialization/RecycledStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Culture.hpp"
#include <algorithm>
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"

namespace Serialization {
using TreeSlots = RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8, 16>;

// Linux XP2 RVA 0x26e6370
OStream& operator<<(OStream& stream, const TreeSlots& slots) {
    using Simulation::MessageStream::Write;
    auto& out = stream.bytes;
    Write(out, 0x10001u);
    Write(out, 16u);
    Write(out, slots.Capacity());
    Write(out, slots.size());
    for (const auto& tree : slots) {
        const auto id = tree.GetTreeId();
        if (slots.Find(id) != &tree) throw std::invalid_argument("tree ID differs from slot");
        Write(out, int(slots.Slot(id)));
        stream << tree;
    }
    Write(out, slots.Generation());
    const auto free = slots.FreeIndices();
    Write(out, unsigned(free.size()));
    Write(out, slots.FirstFree());
    Write(out, free.empty() ? UINT32_MAX : free.back());
    for (auto index : free) Write(out, index);
    return stream;
}

// Linux XP2 RVA 0x26e61c0
IStream& operator>>(IStream& stream, TreeSlots& slots) {
    using namespace Simulation::RecycledStream;
    auto& in = stream.bytes;
    if (word(in) != 0x10001 || word(in) != 16)
        throw std::invalid_argument("unsupported XP2 tree container");
    const auto capacity = word(in);
    if (capacity > slots.limit || capacity % 8) throw std::invalid_argument("invalid tree capacity");
    if (capacity != slots.Capacity()) {
        slots.Destroy();
        slots.Reserve(capacity);
    }
    const auto count = word(in);
    if (count > capacity) throw std::invalid_argument("invalid tree count");
    std::vector<bool> used(capacity);
    for (unsigned i = 0; i < count; ++i) {
        const auto index = word(in);
        if (index >= capacity || used[index]) throw std::invalid_argument("invalid tree slot");
        used[index] = true;
        auto& tree = *slots.AddAt(index);
        stream >> tree;
        if (tree.GetTreeId() == UINT32_MAX || slots.Slot(tree.GetTreeId()) != index)
            throw std::invalid_argument("tree ID differs from slot");
    }
    slots.Generation() = generation(in);
    slots.RestoreFreeIndices(links(in, used, count, slots.size()));
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::BehaviorTree {

int Manager::currentTurn() const { return m_player->game->GetCurrentGameTurn(); }

int Manager::adjustTurns(int turns) const { return grants->AdjustForGameSpeed(turns); }

using TreeSlots = RecycledIDContainer<BehaviorTree>;

// Install an already resolved tree in its native slot.
BehaviorTree& Manager::install(unsigned id, std::string name, unsigned count, Control::ControlPriority priority) {
    if (id == UINT32_MAX) throw std::invalid_argument("invalid tree ID");
    const auto slot = TreeSlots::Slot(id);
    if (m_behaviorTrees.Find(id)) throw std::logic_error("occupied tree slot");
    auto& tree = *m_behaviorTrees.AddAt(id);
    auto& generation = m_behaviorTrees.Generation();
    generation = std::max(generation, id - slot);
    tree.Initialize(count, *this, false);
    tree.InitializeTreeId(id);
    tree.editName() = name.c_str();
    tree.AddToAiControl(*m_player, priority);
    return tree;
}

void Manager::sweep(Control::ControlPriority priority) {
    bool removed;
    do {
        removed = false;
        for (auto it = m_behaviorTrees.begin(); it != m_behaviorTrees.end();) {
            auto& tree = *it;
            ++it;
            removed |= tree.CheckForDestroy(priority);
        }
    } while (removed);
}

// Linux XP2 RVA 0x2112710
GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    return m_triggeredTrees;
}

// Linux XP2 RVA 0x26b8170
GameCore::Player::Instance * Manager::GetOwner() {
    return m_player;
}

// Linux XP2 RVA 0x26b82a0
Blackboard & Manager::EditBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x26b8430
const Blackboard & Manager::GetBlackboard() const {
    return m_blackboard.m_value;
}

namespace {
struct BoardCatalogs {
    std::array<std::vector<unsigned>, dataTypeCount> hashes;
    Blackboard::Catalogs lists{};

    BoardCatalogs() {
        using namespace Definitions;
        using enum DataTypes;
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
            throw std::invalid_argument("missing XP2 blackboard definitions");
        auto add = [&](DataTypes type, const auto& definitions) {
            auto& keys = hashes[unsigned(type)];
            for (const auto& row : definitions) keys.push_back(row->GetTypeHash());
            lists[unsigned(type)] = keys;
        };
        add(UNIT_LIST, GetUnitDefinitions());
        add(TECH_LIST, GetTechnologyDefinitions());
        add(BUILDING_LIST, GetBuildingDefinitions());
        add(IMPROVEMENT_LIST, GetImprovementDefinitions());
        add(DISTRICT_LIST, GetDistrictDefinitions());
        add(CIVICS_LIST, GetCivicDefinitions());
    }
};
} // namespace

// Linux XP2 RVA 0x26e4060
void Manager::Write(Serialization::OStream& stream) const {
    if (!m_player) throw std::invalid_argument("unbound XP2 behavior tree manager");
    Simulation::MessageStream::Write(stream.bytes, 1u);
    Simulation::Initialization::WritePlayerID(stream.bytes, m_player->GetID());
    GetBlackboard().Write(stream.bytes, BoardCatalogs{}.lists);
    stream << m_behaviorTrees;
}

// Linux XP2 RVA 0x26e40e0
void Manager::Read(Serialization::IStream& stream) {
    using Simulation::RecycledStream::word;
    if (word(stream.bytes) != 1) throw std::invalid_argument("unsupported XP2 tree manager version");
    int id;
    Simulation::MessageStream::Read(stream.bytes, id);
    if (unsigned(id) >= 64) throw std::invalid_argument("invalid XP2 tree manager player");
    auto& player = Context::Globals::GetPlayer(PlayerTypes{id});
    if (player.behavior_trees != this || !player.game || !player.ai_control ||
        player.ai_control->owner != &player || (m_player && m_player != &player))
        throw std::invalid_argument("foreign XP2 tree manager");
    // Existing trees release shared slots on teardown. Retire them while
    // those handles still address the old board, before replacing its lists.
    Reset();
    m_player = &player;
    EditBlackboard().Read(stream.bytes, BoardCatalogs{}.lists);
    stream >> m_behaviorTrees;
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4150
Manager::Manager()
    : m_syncArchive(*this, "AI::BehaviorTree::Manager", Simulation::Components::CurrentArchiveSync()) {}

// Linux XP2 RVA 0x26e4390
Manager::~Manager() {
    // A standalone city pool can outlive its player's tree manager.
    if (m_player && m_player->behavior_trees == this) m_player->behavior_trees = nullptr;
}

// Linux XP2 RVA 0x26e4460
void Manager::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    if (player && player->ai_control) player->ai_control->owner = player;
    EditBlackboard().Initialize();
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4490
void Manager::InitializeLists() {
    auto* game = m_player->game;
    auto* active = Context::Globals::GetGame();
    if (game && GlobalAi::HasAiPersonality(m_player) && Context::Globals::GetContext() &&
        Context::Globals::GetDefinitions() && active && active->HasGlobalAi()) {
        if (auto* db = Context::Globals::GetGameplayDatabase()) {
            // 0x2f05448, 0x2f0575e, 0x2f0559b. Manager queries use NodeId.
            m_treeCountQuery.reset(db->Query(
                "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT "
                "ON BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
            m_treeNodesQuery.reset(db->Query(
                "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeId, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
                "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY BTN.NodeId", -1));
            m_treeNodeDataQuery.reset(db->Query(
                "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD "
                "INNER JOIN BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName "
                "INNER JOIN NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType "
                "INNER JOIN DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? "
                "AND TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));
            const auto leader = GlobalAi::GetLeaderType(m_player);
            if (leader != LeaderTypes{-1}) {
                const auto* row = Definitions::GetLeaderDefinitions().At(unsigned(leader));
                active->GetGlobalAi().GetTriggeredTreesHandler().ExecuteLeaderQuery(
                    m_triggeredTrees, row->GetLeaderType(), CivilizationTypes{m_player->GetCivilizationType(game->config)},
                    HandicapTypes{m_player->difficulty});
            }
        }
    }
    connection = std::make_shared<int>();
    bindTurns(false);

    m_aiEventSignal.Unsubscribe();
    m_connectionSignal.Unsubscribe();
    m_disconnectionSignal.Unsubscribe();
    if (!game) return;
    if (!m_player->player_signals) m_player->player_signals = std::make_unique<Player::Signals>();
    m_aiEventSignal = m_player->GetSignals().unit_event.SubscribeHandle(
        [this](AiEvent event, GameModifierAnalysis* trigger) { OnAiEvent(event, trigger); });
    auto& signals = game->GetSignals();
    const auto changed = [this](int id) { OnPlayerConnectionChange(PlayerTypes{id}); };
    m_connectionSignal = signals.player_connected.SubscribeHandle(changed);
    m_disconnectionSignal = signals.player_disconnected.SubscribeHandle(changed);
}

// Activation and polling are also available to standalone tree hosts. XP2
// adds the tree end callback after Homeland and Tactical during postload.
void Manager::bindTurns(bool postLoad) {
    if (!connection) return;
    auto& control = m_player->GetAiControlManager();
    // Postload slots resolve the current owner. Replacing a tree manager
    // must not append a second set after an earlier cache reconstruction.
    if (control.turn_cache) return;
    const std::weak_ptr<int> live = connection;
    auto activate = [this, live](int priority, bool first, GameCore::Random&) {
        if (!live.expired()) DoTurnActivate(Control::ControlPriority{priority}, first);
    };
    auto poll = [this, live](int priority) {
        return live.expired() || DoTurn(Control::ControlPriority{priority});
    };
    auto finish = [this, live](int priority) {
        if (!live.expired() && priority >= 0) DoTurnEnd(Control::ControlPriority{priority});
    };
    using Listener = Control::Manager::Listener;
    auto entry = std::find_if(control.listeners.begin(), control.listeners.end(), [](const auto& slot) {
        const auto* fn = std::get_if<Listener>(&slot);
        return fn && fn->template target<decltype(activate)>();
    });
    if (entry == control.listeners.end()) control.listeners.emplace_back(Listener{activate});
    else *entry = Listener{activate};
    auto update = std::find_if(control.update.begin(), control.update.end(), [](const auto& fn) {
        return fn.template target<decltype(poll)>();
    });
    if (update == control.update.end()) control.update.emplace_back(poll);
    else *update = poll;
    std::erase_if(control.finish, [](const auto& fn) { return fn.template target<decltype(finish)>(); });
    if (postLoad) control.finish.emplace_back(finish);
}

// Linux XP2 RVA 0x26e4860
void Manager::InitializeArchive() {
    const Player::ComponentID id{GameCore::PlayerTypes(m_player->id), 0, Player::ComponentID::AI_BEHAVIORTREE_MANAGER};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(3);
}

// Linux XP2 RVA 0x26e4910
void Manager::InitializePostLoad() {
    for (auto& tree : m_behaviorTrees) tree.InitializePostLoad();
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e49b0
void Manager::Reset() {
    EditBlackboard().Clear();
    m_behaviorTrees.Clear();
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    connection.reset();
    m_aiEventSignal.Unsubscribe();
    m_connectionSignal.Unsubscribe();
    m_disconnectionSignal.Unsubscribe();
    m_triggeredTrees.clear();
}

// Linux XP2 RVA 0x26e4ae0
BehaviorTree* Manager::CreateBehaviorTree(const String::Basic& treeName, const String::Basic& ownerName, BehaviorTree* parentTree, const char* parentTag) {
    if (parentTree) return nullptr;
    const auto& actor = m_player->game->config.GetPlayerConfiguration(m_player->id);
    if (actor.IsHuman() || (!actor.IsMinor() && actor.level != Simulation::Initialization::barbarian &&
                            actor.level != Simulation::Initialization::free_cities)) return nullptr;
    BehaviorTree* tree = nullptr;
    const unsigned id = m_behaviorTrees.Add(&tree);
    if (!tree) return nullptr;
    auto* active = Context::Globals::GetGame();
    const auto* registry = active ? active->components : nullptr;
    if (registry && registry->behavior_tree_factory_index < registry->GetComponentCount())
        Factory::Get().CopyBehaviorTree(*tree, treeName, ownerName, *this);
    if (!tree->IsInitialized()) {
        m_behaviorTrees.Remove(id);
        return nullptr;
    }
    tree->InitializeTreeId(id);
    return tree;
}

// Linux XP2 RVA 0x26e4bf0
BehaviorTree* Manager::CreateOneUseBehaviorTree(const String::Basic& treeName, const String::Basic& ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4c10
void Manager::DestroyTree(unsigned id, unsigned operationId) {
    if (id != UINT32_MAX) m_behaviorTrees.Remove(id);
    if (operationId != UINT32_MAX) m_player->GetMilitaryAI().EndOperation(operationId);
}

// Linux XP2 RVA 0x26e4c50
void Manager::RemoveTree(unsigned id) {
    if (auto* tree = FindById(id)) tree->MarkForDestroy();
}

// Linux XP2 RVA 0x26e4c70
BehaviorTree * Manager::FindById(unsigned id) {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// Linux XP2 RVA 0x26e4cb0
const BehaviorTree * Manager::FindById(unsigned id) const {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// XP2 pending 0x26e4cf0
::FAutoArchive * Manager::CreateBehaviorTree(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x26e4cf0: push   r15
    0x26e4cf2: push   r14
    0x26e4cf4: push   r12
    0x26e4cf6: push   rbx
    0x26e4cf7: push   rax
    0x26e4cf8: mov    r14,rsi
    0x26e4cfb: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x26e4d00: mov    r12,rsp
    0x26e4d03: mov    rdi,r12
    0x26e4d06: mov    rsi,rax
    0x26e4d09: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26e4d0e: mov    rdi,r12
    0x26e4d11: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26e4d16: mov    edi,eax
    0x26e4d18: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e4d1d: mov    rdi,rax
    0x26e4d20: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26e4d25: mov    r15,rax
    0x26e4d28: lea    rbx,[r15+0x358]
    0x26e4d2f: mov    rdi,r12
    0x26e4d32: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4d37: mov    rdi,rbx
    0x26e4d3a: mov    esi,eax
    0x26e4d3c: call   1f6b510 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::AddAt(unsigned int)@plt>
    0x26e4d41: mov    rbx,rax
    0x26e4d44: test   rbx,rbx
    0x26e4d47: je     26e4d75
    0x26e4d49: mov    rdi,rbx
    0x26e4d4c: call   1e57750 <GameCore::AI::BehaviorTree::BehaviorTree::GetAutoArchive()@plt>
    0x26e4d51: mov    rdi,rax
    0x26e4d54: mov    rsi,r14
    0x26e4d57: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x26e4d5c: mov    QWORD PTR [rbx+0x230],r15
    0x26e4d63: mov    rdi,rbx
    0x26e4d66: call   1e093e0 <GameCore::AI::BehaviorTree::BehaviorTree::SyncDefsToBlackboard()@plt>
    0x26e4d6b: mov    rdi,rbx
    0x26e4d6e: call   1e57750 <GameCore::AI::BehaviorTree::BehaviorTree::GetAutoArchive()@plt>
    0x26e4d73: jmp    26e4d77
    0x26e4d75: xor    eax,eax
    0x26e4d77: add    rsp,0x8
    0x26e4d7b: pop    rbx
    0x26e4d7c: pop    r12
    0x26e4d7e: pop    r14
    0x26e4d80: pop    r15
    0x26e4d82: ret
    */
    xp2::unimplemented(0x26e4cf0);
}

// Linux XP2 RVA 0x26e4d90
bool Manager::DestroyBehaviorTree(::FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id{destroyArchive.GetID()};
    auto& manager = Context::Globals::GetPlayer(id.GetPlayer()).GetBehaviorTreeManager();
    // The archive callback looks up the physical slot, unlike FindById.
    if (!manager.m_behaviorTrees.Find(id.GetID())) return false;
    manager.m_behaviorTrees.Remove(id.GetID());
    return true;
}

// Linux XP2 RVA 0x26e4e00
void Manager::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation)
        for (auto& tree : m_behaviorTrees) tree.Reset(priority, firstActivation);
}

// Linux XP2 RVA 0x26e4ea0
bool Manager::DoTurn(Control::ControlPriority priority) {
    bool done = true;
    for (auto& tree : m_behaviorTrees) done &= tree.Update(priority);
    sweep(priority);
    return done;
}

// Linux XP2 RVA 0x26e4fc0
void Manager::OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    const auto index = unsigned(aiEvent);
    if (index >= m_triggeredTrees.size()) return;
    const auto& info = m_triggeredTrees[index];
    if (info.OpName.empty()) {
        if (info.TreeName.empty()) return;
        const auto* event = Definitions::GetAiEventDefinitions().At(index);
        auto* tree = CreateOneUseBehaviorTree(info.TreeName.c_str(), event->GetEventType());
        if (!tree) return;
        tree->AddToAiControl(*m_player, Control::ControlPriority{info.Priority});
        if (!trigger) return;
        const auto controller = tree->GetControlId();
        for (unsigned id : trigger->UnitList) {
            auto* unit = m_player->EditUnits()->FindByID(id);
            if (!unit) continue;
            unit->SetAiController(controller);
            if (auto* view = m_player->GetAiControlManager().findUnit(id); view && view->record == unit)
                view->controller = controller;
            unit->SetAiGoal(PlotCoord::Default());
        }
        tree->AssignTrigger(*trigger);
        return;
    }

    // 0x26e519d takes only the first unit as the target, even if its
    // slot is stale. Every surviving unit can still join team zero.
    auto target = PlotCoord::Default();
    if (trigger && !trigger->UnitList.empty()) {
        if (const auto* unit = m_player->EditUnits()->FindByID(trigger->UnitList.front()))
            target = unit->GetLocation();
    }
    auto* operation = m_player->GetMilitaryAI().StartMilitaryOperation(Utilities::MakeHash(info.OpName.c_str()), target, true);
    if (!operation) return;
    if (trigger) {
        for (unsigned id : trigger->UnitList)
            if (auto* unit = m_player->EditUnits()->FindByID(id)) operation->AssignToTeam(unit, 0);
        if (auto* tree = FindById(operation->GetTreeManagerId())) tree->AssignTrigger(*trigger);
    }
    if (!operation->GetTargetPoint().IsValid()) operation->ForceTargetSwitch();
}

// Linux XP2 RVA 0x26e5300
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    if (int(player) != m_player->GetID() || !m_player->game->GetConfiguration(int(player)).IsHuman()) return;
    m_behaviorTrees.Clear();
}

// Linux XP2 RVA 0x26e5350
void Manager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTriggeredTreesHandler();
    handler.ExecuteAgendaQuery(m_triggeredTrees, agenda, HandicapTypes{m_player->difficulty});
}

// Linux XP2 RVA 0x26e53a0
void Manager::DoTurnEnd(Control::ControlPriority priority) {
    for (auto& tree : m_behaviorTrees) tree.DoGameCoreActions(priority);
    sweep(priority);
}

} // namespace GameCore::AI::BehaviorTree
