#include "GameCore/AI/BehaviorTree/Manager.hpp"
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
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {

int Manager::currentTurn() const { return m_player->game->GetCurrentGameTurn(); }

int Manager::adjustTurns(int turns) const { return grants->AdjustForGameSpeed(turns); }

using TreeSlots = RecycledIDContainer<BehaviorTree>;

void Manager::recycle(unsigned slot) {
    if (m_behaviorTrees.erase(slot)) freeSlots.push_front(slot);
}

// Install an already resolved tree in its native slot.
BehaviorTree& Manager::install(unsigned id, std::string name, unsigned count, Control::ControlPriority priority) {
    if (id == UINT32_MAX) throw std::invalid_argument("invalid tree ID");
    const auto slot = TreeSlots::Slot(id);
    while (capacity <= slot) TreeSlots::AddBlock(capacity, freeSlots);
    auto [it, inserted] = m_behaviorTrees.try_emplace(slot);
    if (!inserted) throw std::logic_error("occupied tree slot");
    std::erase(freeSlots, slot);
    generation = std::max(generation, id - slot);
    auto& tree = it->second;
    tree.Initialize(count, *this, false);
    tree.InitializeTreeId(id);
    tree.m_name = std::move(name);
    tree.AddToAiControl(*m_player, priority);
    return tree;
}

void Manager::sweep(Control::ControlPriority priority) {
    bool removed;
    do {
        removed = false;
        for (auto it = m_behaviorTrees.begin(); it != m_behaviorTrees.end();) {
            auto& tree = (it++)->second;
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
    m_syncArchive.variables[0].dirty = true;
    return m_blackboard;
}

// Linux XP2 RVA 0x26b8430
const Blackboard & Manager::GetBlackboard() const {
    return m_blackboard;
}

// XP2 pending 0x26e4060
void Manager::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26e4060: push   r14
    0x26e4062: push   rbx
    0x26e4063: push   rax
    0x26e4064: mov    rbx,rsi
    0x26e4067: mov    r14,rdi
    0x26e406a: mov    DWORD PTR [rsp+0x4],0x1
    0x26e4072: lea    rsi,[rsp+0x4]
    0x26e4077: mov    rdi,rbx
    0x26e407a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26e407f: mov    rdi,QWORD PTR [r14+0x338]
    0x26e4086: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26e408b: mov    DWORD PTR [rsp],eax
    0x26e408e: mov    rsi,rsp
    0x26e4091: mov    rdi,rbx
    0x26e4094: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26e4099: lea    rsi,[r14+0x110]
    0x26e40a0: mov    rdi,rbx
    0x26e40a3: call   1f15fa0 <Serialization::OStream& operator<< <GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>(Serialization::OStream&, FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager> const&)@plt>
    0x26e40a8: lea    rsi,[r14+0x358]
    0x26e40af: mov    rdi,rbx
    0x26e40b2: call   1f193a0 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u> const&)@plt>
    0x26e40b7: add    rsp,0x8
    0x26e40bb: pop    rbx
    0x26e40bc: pop    r14
    0x26e40be: ret
    */
    xp2::unimplemented(0x26e4060);
}

// XP2 pending 0x26e40e0
void Manager::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26e40e0: push   r14
    0x26e40e2: push   rbx
    0x26e40e3: push   rax
    0x26e40e4: mov    r14,rsi
    0x26e40e7: mov    rbx,rdi
    0x26e40ea: lea    rsi,[rsp+0x4]
    0x26e40ef: mov    rdi,r14
    0x26e40f2: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26e40f7: mov    rsi,rsp
    0x26e40fa: mov    rdi,r14
    0x26e40fd: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26e4102: mov    edi,DWORD PTR [rsp]
    0x26e4105: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e410a: mov    QWORD PTR [rbx+0x338],rax
    0x26e4111: lea    rsi,[rbx+0x110]
    0x26e4118: mov    rdi,r14
    0x26e411b: call   1f406a0 <Serialization::IStream& operator>><GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>(Serialization::IStream&, FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>&)@plt>
    0x26e4120: lea    rsi,[rbx+0x358]
    0x26e4127: mov    rdi,r14
    0x26e412a: call   1e65510 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>&)@plt>
    0x26e412f: mov    rdi,rbx
    0x26e4132: call   1e00f40 <GameCore::AI::BehaviorTree::Manager::InitializeLists()@plt>
    0x26e4137: mov    rdi,rbx
    0x26e413a: call   1f23e60 <GameCore::AI::BehaviorTree::Manager::InitializeArchive()@plt>
    0x26e413f: add    rsp,0x8
    0x26e4143: pop    rbx
    0x26e4144: pop    r14
    0x26e4146: ret
    */
    xp2::unimplemented(0x26e40e0);
}

// Linux XP2 RVA 0x26e4150
Manager::Manager() {
    m_syncArchive.Register("m_blackboard", &m_blackboard);
}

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
    auto& control = m_player->GetAiControlManager();
    connection = std::make_shared<int>();
    const std::weak_ptr<int> live = connection;
    control.listeners.emplace_back(GameCore::AI::Control::Manager::Listener{
        [this, live](int priority, bool first, GameCore::Random&) {
            if (!live.expired()) DoTurnActivate(static_cast<Control::ControlPriority>(priority), first);
        }});
    control.update.emplace_back([this, live](int priority) {
        return live.expired() || DoTurn(static_cast<Control::ControlPriority>(priority));
    });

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

// Linux XP2 RVA 0x26e4860
void Manager::InitializeArchive() {
    const Player::ComponentID id{static_cast<std::int16_t>(m_player->id), 0x3e, 0};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(3);
}

// XP2 pending 0x26e4910
void Manager::InitializePostLoad() {
    /* XP2 assembly
    0x26e4910: push   r14
    0x26e4912: push   rbx
    0x26e4913: sub    rsp,0x18
    0x26e4917: mov    rbx,rdi
    0x26e491a: add    rbx,0x358
    0x26e4921: mov    rdi,rbx
    0x26e4924: call   1e9c1d0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::begin()@plt>
    0x26e4929: mov    QWORD PTR [rsp+0x10],rax
    0x26e492e: mov    rdi,rbx
    0x26e4931: call   1ee2fe0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::end()@plt>
    0x26e4936: mov    QWORD PTR [rsp+0x8],rax
    0x26e493b: lea    rdi,[rsp+0x10]
    0x26e4940: lea    rsi,[rsp+0x8]
    0x26e4945: call   1eac940 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator const&)@plt>
    0x26e494a: test   al,al
    0x26e494c: je     26e4987
    0x26e494e: lea    rbx,[rsp+0x10]
    0x26e4953: lea    r14,[rsp+0x8]
    0x26e4958: nop    DWORD PTR [rax+rax*1+0x0]
    0x26e4960: mov    rdi,rbx
    0x26e4963: call   1e0d830 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator*()@plt>
    0x26e4968: mov    rdi,rax
    0x26e496b: call   1f0ede0 <GameCore::AI::BehaviorTree::BehaviorTree::InitializePostLoad()@plt>
    0x26e4970: mov    rdi,rbx
    0x26e4973: call   1ec4840 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator++()@plt>
    0x26e4978: mov    rdi,rbx
    0x26e497b: mov    rsi,r14
    0x26e497e: call   1eac940 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::iterator const&)@plt>
    0x26e4983: test   al,al
    0x26e4985: jne    26e4960
    0x26e4987: add    rsp,0x18
    0x26e498b: pop    rbx
    0x26e498c: pop    r14
    0x26e498e: ret
    */
    xp2::unimplemented(0x26e4910);
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e49b0
void Manager::Reset() {
    EditBlackboard().Clear();
    m_behaviorTrees.clear();
    TreeSlots::ClearFreeSlots(freeSlots, capacity);
    generation = 0;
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
BehaviorTree* Manager::CreateBehaviorTree(const std::string& treeName, const std::string& ownerName, BehaviorTree* parentTree, const char* parentTag) {
    /* XP2 assembly
    0x26e4ae0: push   rbp
    0x26e4ae1: push   r15
    0x26e4ae3: push   r14
    0x26e4ae5: push   r13
    0x26e4ae7: push   r12
    0x26e4ae9: push   rbx
    0x26e4aea: sub    rsp,0x18
    0x26e4aee: mov    r12,rdx
    0x26e4af1: mov    rbp,rsi
    0x26e4af4: mov    rbx,rdi
    0x26e4af7: test   rcx,rcx
    0x26e4afa: je     26e4b03
    0x26e4afc: xor    eax,eax
    0x26e4afe: jmp    26e4bc0
    0x26e4b03: mov    QWORD PTR [rsp+0x8],0x0
    0x26e4b0c: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e4b13: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26e4b18: test   al,al
    0x26e4b1a: jne    26e4bbb
    0x26e4b20: lea    r15,[rbx+0x358]
    0x26e4b27: lea    rsi,[rsp+0x8]
    0x26e4b2c: mov    rdi,r15
    0x26e4b2f: call   1eaaf90 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Add(GameCore::AI::BehaviorTree::BehaviorTree**)@plt>
    0x26e4b34: mov    r14d,eax
    0x26e4b37: cmp    QWORD PTR [rsp+0x8],0x0
    0x26e4b3d: je     26e4bbb
    0x26e4b3f: lea    r13,[rsp+0x10]
    0x26e4b44: mov    rdi,r13
    0x26e4b47: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26e4b4c: lea    rsi,[rip+0x84fa49]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x26e4b53: xor    eax,eax
    0x26e4b55: mov    rdi,r13
    0x26e4b58: mov    edx,r14d
    0x26e4b5b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26e4b60: call   1f87b70 <GameCore::AI::BehaviorTree::Factory::Get()@plt>
    0x26e4b65: mov    rsi,QWORD PTR [rsp+0x8]
    0x26e4b6a: mov    rdi,rax
    0x26e4b6d: mov    rdx,rbp
    0x26e4b70: mov    rcx,r12
    0x26e4b73: mov    r8,rbx
    0x26e4b76: call   1f472f0 <GameCore::AI::BehaviorTree::Factory::CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::AI::BehaviorTree::Manager&) const@plt>
    0x26e4b7b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e4b80: call   1e46a00 <GameCore::AI::BehaviorTree::BehaviorTree::IsInitialized() const@plt>
    0x26e4b85: test   al,al
    0x26e4b87: je     26e4b9d
    0x26e4b89: mov    rdi,QWORD PTR [rsp+0x8]
    0x26e4b8e: test   rdi,rdi
    0x26e4b91: je     26e4bb1
    0x26e4b93: mov    esi,r14d
    0x26e4b96: call   1f69160 <GameCore::AI::BehaviorTree::BehaviorTree::InitializeTreeId(unsigned int)@plt>
    0x26e4b9b: jmp    26e4bb1
    0x26e4b9d: mov    rdi,r15
    0x26e4ba0: mov    esi,r14d
    0x26e4ba3: call   1f4e2f0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Remove(unsigned int)@plt>
    0x26e4ba8: mov    QWORD PTR [rsp+0x8],0x0
    0x26e4bb1: lea    rdi,[rsp+0x10]
    0x26e4bb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e4bbb: mov    rax,QWORD PTR [rsp+0x8]
    0x26e4bc0: add    rsp,0x18
    0x26e4bc4: pop    rbx
    0x26e4bc5: pop    r12
    0x26e4bc7: pop    r13
    0x26e4bc9: pop    r14
    0x26e4bcb: pop    r15
    0x26e4bcd: pop    rbp
    0x26e4bce: ret
    0x26e4bcf: mov    rbx,rax
    0x26e4bd2: lea    rdi,[rsp+0x10]
    0x26e4bd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26e4bdc: mov    rdi,rbx
    0x26e4bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (parentTree) return nullptr;
    const auto& actor = m_player->game->config.GetPlayerConfiguration(m_player->id);
    if (actor.IsHuman() || (!actor.IsMinor() && actor.level != Simulation::Initialization::barbarian &&
                            actor.level != Simulation::Initialization::free_cities)) return nullptr;
    if (freeSlots.empty()) TreeSlots::AddBlock(capacity, freeSlots);
    if (freeSlots.empty()) return nullptr;
    const unsigned slot = freeSlots.front();
    freeSlots.pop_front();
    auto& tree = m_behaviorTrees.try_emplace(slot).first->second;
    generation += TreeSlots::limit;
    const unsigned id = generation | slot;
    auto* active = Context::Globals::GetGame();
    if (active && active->components && active->components->behavior_tree_factory_index < active->components->GetComponentCount())
        Factory::Get().CopyBehaviorTree(tree, treeName, ownerName, *this);
    if (!tree.IsInitialized()) {
        recycle(slot);
        return nullptr;
    }
    tree.InitializeTreeId(id);
    return &tree;
}

// Linux XP2 RVA 0x26e4bf0
BehaviorTree* Manager::CreateOneUseBehaviorTree(const std::string& treeName, const std::string& ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4c10
void Manager::DestroyTree(unsigned id, unsigned operationId) {
    if (id != UINT32_MAX) recycle(TreeSlots::Slot(id));
    if (operationId != UINT32_MAX) m_player->GetMilitaryAI().EndOperation(operationId);
}

// Linux XP2 RVA 0x26e4c50
void Manager::RemoveTree(unsigned id) {
    if (auto* tree = FindById(id)) tree->MarkForDestroy();
}

// Linux XP2 RVA 0x26e4c70
BehaviorTree * Manager::FindById(unsigned id) {
    if (id == UINT32_MAX) return nullptr;
    const auto it = m_behaviorTrees.find(RecycledIDContainer<BehaviorTree>::Slot(id));
    return it != m_behaviorTrees.end() && it->second.GetTreeId() == id ? &it->second : nullptr;
}

// Linux XP2 RVA 0x26e4cb0
const BehaviorTree * Manager::FindById(unsigned id) const {
    if (id == UINT32_MAX) return nullptr;
    const auto it = m_behaviorTrees.find(RecycledIDContainer<BehaviorTree>::Slot(id));
    return it != m_behaviorTrees.end() && it->second.GetTreeId() == id ? &it->second : nullptr;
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

// XP2 pending 0x26e4d90
bool Manager::DestroyBehaviorTree(::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x26e4d90: push   r14
    0x26e4d92: push   rbx
    0x26e4d93: push   rax
    0x26e4d94: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x26e4d99: mov    r14,rsp
    0x26e4d9c: mov    rdi,r14
    0x26e4d9f: mov    rsi,rax
    0x26e4da2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x26e4da7: mov    rdi,r14
    0x26e4daa: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x26e4daf: mov    edi,eax
    0x26e4db1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26e4db6: mov    rdi,rax
    0x26e4db9: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x26e4dbe: mov    rbx,rax
    0x26e4dc1: add    rbx,0x358
    0x26e4dc8: mov    rdi,r14
    0x26e4dcb: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4dd0: mov    rdi,rbx
    0x26e4dd3: mov    esi,eax
    0x26e4dd5: call   1fa12a0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Find(unsigned int) const@plt>
    0x26e4dda: test   rax,rax
    0x26e4ddd: je     26e4df5
    0x26e4ddf: mov    rdi,rsp
    0x26e4de2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26e4de7: mov    rdi,rbx
    0x26e4dea: mov    esi,eax
    0x26e4dec: call   1f4e2f0 <RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8u, 16u>::Remove(unsigned int)@plt>
    0x26e4df1: mov    al,0x1
    0x26e4df3: jmp    26e4df7
    0x26e4df5: xor    eax,eax
    0x26e4df7: add    rsp,0x8
    0x26e4dfb: pop    rbx
    0x26e4dfc: pop    r14
    0x26e4dfe: ret
    */
    xp2::unimplemented(0x26e4d90);
}

// Linux XP2 RVA 0x26e4e00
void Manager::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation)
        for (auto& [slot, tree] : m_behaviorTrees) tree.Reset(priority, firstActivation);
}

// Linux XP2 RVA 0x26e4ea0
bool Manager::DoTurn(Control::ControlPriority priority) {
    bool done = true;
    for (auto& [slot, tree] : m_behaviorTrees) done &= tree.Update(priority);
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
        auto* tree = CreateOneUseBehaviorTree(info.TreeName, event->GetEventType());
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
    m_behaviorTrees.clear();
    TreeSlots::ClearFreeSlots(freeSlots, capacity);
    generation = 0;
}

// XP2 pending 0x26e5350
void Manager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x26e5350: push   rbp
    0x26e5351: push   r14
    0x26e5353: push   rbx
    0x26e5354: mov    r14d,esi
    0x26e5357: mov    rbx,rdi
    0x26e535a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26e535f: mov    rdi,rax
    0x26e5362: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26e5367: mov    rdi,rax
    0x26e536a: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x26e536f: mov    rbp,rax
    0x26e5372: mov    rdi,QWORD PTR [rbx+0x338]
    0x26e5379: lea    rbx,[rbx+0x340]
    0x26e5380: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x26e5385: mov    rdi,rbp
    0x26e5388: mov    rsi,rbx
    0x26e538b: mov    edx,r14d
    0x26e538e: mov    ecx,eax
    0x26e5390: pop    rbx
    0x26e5391: pop    r14
    0x26e5393: pop    rbp
    0x26e5394: jmp    1e57150 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::TriggeredTreeInfo, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x26e5350);
}

// Linux XP2 RVA 0x26e53a0
void Manager::DoTurnEnd(Control::ControlPriority priority) {
    for (auto& [slot, tree] : m_behaviorTrees) tree.DoGameCoreActions(priority);
    sweep(priority);
}

} // namespace GameCore::AI::BehaviorTree
